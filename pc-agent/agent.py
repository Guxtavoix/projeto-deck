"""
Projeto Deck - agente do PC
Le CPU, GPU, RAM e temperaturas e manda pro display pela USB (serial).

Protocolo (1 linha por segundo):
    PC,<cpu%>,<gpu%>,<ram%>,<cpuTemp>,<gpuTemp>

Temperaturas no Windows: abra o LibreHardwareMonitor e ative
Options > Remote Web Server (porta 8085). Sem ele, as temperaturas vao como 0.
"""
import json
import shutil
import subprocess
import sys
import time
import urllib.request

import psutil
import serial
import serial.tools.list_ports

ESPRESSIF_VID = 0x303A          # USB nativo do ESP32-S3
BAUD = 115200
LHM_URL = "http://localhost:8085/data.json"
INTERVAL = 1.0


def find_port():
    """Procura a placa pelo ID USB da Espressif (ou chips USB-serial comuns)."""
    for p in serial.tools.list_ports.comports():
        if p.vid == ESPRESSIF_VID:
            return p.device
    for p in serial.tools.list_ports.comports():
        desc = (p.description or "").lower()
        if any(k in desc for k in ("cp210", "ch340", "ch343", "usb serial", "jtag")):
            return p.device
    return None


def lhm_sensors():
    """Le temperaturas e carga da GPU do LibreHardwareMonitor (se estiver rodando)."""
    try:
        with urllib.request.urlopen(LHM_URL, timeout=0.5) as r:
            tree = json.load(r)
    except Exception:
        return {}

    found = {}

    def walk(node):
        text = node.get("Text", "")
        value = node.get("Value", "")
        if value:
            try:
                num = float(value.split()[0].replace(",", "."))
            except ValueError:
                num = None
            if num is not None:
                if "°C" in value and text in ("CPU Package", "Core (Tctl/Tdie)", "Core Average"):
                    found.setdefault("cpu_t", num)
                elif "°C" in value and text in ("GPU Core", "GPU Hot Spot"):
                    found.setdefault("gpu_t", num)
                elif "%" in value and text in ("GPU Core", "D3D 3D"):
                    found.setdefault("gpu", num)
        for child in node.get("Children", []):
            walk(child)

    walk(tree)
    return found


def nvidia_gpu_load():
    """Plano B pra uso da GPU em placas NVIDIA."""
    if not shutil.which("nvidia-smi"):
        return None
    try:
        out = subprocess.check_output(
            ["nvidia-smi", "--query-gpu=utilization.gpu,temperature.gpu",
             "--format=csv,noheader,nounits"],
            timeout=1, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0),
        ).decode().strip().split(",")
        return float(out[0]), float(out[1])
    except Exception:
        return None


def read_stats():
    cpu = psutil.cpu_percent(interval=None)
    ram = psutil.virtual_memory().percent
    s = lhm_sensors()
    gpu, gpu_t = s.get("gpu", 0.0), s.get("gpu_t", 0.0)
    if not gpu:
        nv = nvidia_gpu_load()
        if nv:
            gpu, gpu_t = nv[0], gpu_t or nv[1]
    return cpu, gpu, ram, s.get("cpu_t", 0.0), gpu_t


def main():
    psutil.cpu_percent(interval=None)        # primeira leitura "aquece" o contador
    ser = None
    while True:
        try:
            if ser is None:
                port = find_port()
                if not port:
                    time.sleep(3)
                    continue
                ser = serial.Serial(port, BAUD, timeout=1)
                print(f"Conectado em {port}")

            cpu, gpu, ram, cpu_t, gpu_t = read_stats()
            line = f"PC,{cpu:.0f},{gpu:.0f},{ram:.0f},{cpu_t:.0f},{gpu_t:.0f}\n"
            ser.write(line.encode())
            time.sleep(INTERVAL)

        except (serial.SerialException, OSError):
            print("Display desconectado, tentando de novo...")
            try:
                if ser:
                    ser.close()
            except Exception:
                pass
            ser = None
            time.sleep(3)
        except KeyboardInterrupt:
            sys.exit(0)


if __name__ == "__main__":
    main()
