# Projeto Deck

Display de mesa com **ESP32-S3** e tela touch de 3,5": relógio, clima, status do PC (CPU, GPU, RAM, temperaturas), atalhos tipo **Stream Deck** com teclas mecânicas, knob de volume e tela de descanso com GIF.

O projeto começou reaproveitando as baterias de pods descartáveis (células 17350) e virou uma estação de controle pra mesa do escritório.

![Projeto Deck: display de mesa com tela, teclas mecânicas e knob](docs/render.png)

<sub>Render conceitual do projeto finalizado.</sub>

---

## ✨ Funcionalidades

| Tela | O que mostra |
|---|---|
| **Início** | Hora, data e clima de Cascavel (Open-Meteo) |
| **PC** | Uso e temperatura de CPU/GPU, RAM e música tocando |
| **Atalhos** | 6 teclas configuráveis (mute, play/pause, próxima, pasta, print, bloquear) |
| **Descanso** | GIF animado, que entra sozinho depois de 30s sem uso |

- **Knob (encoder):** gira pra mudar o volume, clique troca de tela, segurar ativa o mute
- **LED RGB de status:** azul = ok, laranja = CPU esquentando, vermelho = CPU acima de 75°C
- **Agente do PC:** script Python que manda os dados do computador pela USB

---

## 🗂️ Estrutura

```
Projeto Deck/
├── firmware/            # código do ESP32-S3 (roda no Wokwi e na placa)
│   ├── sketch.ino       # setup() e loop(): junta os módulos
│   ├── config.h         # pinos, Wi-Fi, URL do clima, cores
│   ├── state.h          # variáveis de estado
│   ├── ui_common.h      # utilidades de desenho e cabeçalho
│   ├── screen_home.h    # tela Início
│   ├── screen_pc.h      # tela PC
│   ├── screen_deck.h    # tela Atalhos
│   ├── screen_gif.h     # tela Descanso (GIF)
│   ├── overlays.h       # avisos e barra de volume
│   ├── render.h         # redesenho da tela atual
│   ├── led.h            # LED RGB de status
│   ├── weather.h        # busca do clima
│   ├── pc_link.h        # recebe os dados do PC pela serial
│   ├── input.h          # teclas e encoder
│   ├── gif_data.h       # GIF de descanso convertido em código
│   ├── diagram.json     # circuito do Wokwi
│   └── libraries.txt    # bibliotecas do Wokwi
├── pc-agent/
│   ├── agent.py         # agente do PC (CPU/GPU/RAM/temperaturas → serial)
│   └── requirements.txt
└── docs/                # imagens, mapa de ligações, render
```

---

## 🧪 Rodando no simulador (Wokwi)

1. Em [wokwi.com](https://wokwi.com), crie um projeto **ESP32-S3**.
2. Cole o `sketch.ino` e o `diagram.json`.
3. Crie uma aba pra **cada arquivo `.h`** da pasta `firmware/` e para o `libraries.txt`, com o mesmo nome.
4. Clique em **▶ Play**.

**Controles na simulação**
- Teclas **1–6** do teclado = atalhos
- Knob: gira = volume, clique = próxima tela, segurar = mute
- Pra simular os dados do PC, digite no Serial Monitor: `PC,42,18,63,58,47` (cpu, gpu, ram, temp CPU, temp GPU)

---

## 🔌 Ligações (simulação)

| Componente | Pino | GPIO |
|---|---|---|
| Tela | CS / DC / RST | 10 / 9 / 8 |
| Tela | MOSI / SCK / MISO | 11 / 12 / 13 |
| Teclas 1–6 | um pino de cada | 4, 5, 6, 7, 15, 16 |
| Encoder | CLK / DT / SW | 17 / 18 / 21 |
| LED RGB | R / G / B | 38 / 39 / 40 |

O outro pino das teclas, o GND do encoder e o COM do LED vão no **GND**. Os VCCs vão no **3V3**.

Na placa real (ESP32-S3 3.5" touch, driver ST77922 via QSPI), a tela já vem ligada na própria placa. As teclas e o encoder entram por um **MCP23017** no conector I2C.

---

## 💻 Agente do PC

```bash
cd pc-agent
pip install -r requirements.txt
python agent.py
```

- Acha a placa sozinho pela USB e reconecta se desconectar
- **Temperaturas no Windows:** abra o [LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor) e ative *Options → Remote Web Server*
- Pra iniciar junto com o Windows: gere um `.exe` com `pyinstaller --noconsole --onefile agent.py` e crie uma tarefa no Agendador de Tarefas ("ao fazer logon", com privilégios mais altos)

---

## 🛠️ Hardware

| Item | Uso |
|---|---|
| ESP32-S3 3.5" touch (N16R8, 320×480) | Placa principal: tela, Wi-Fi, carregador de bateria |
| 3× bateria 17350 (de pods reaproveitados) | ~2550 mAh em paralelo, com proteção DW01 |
| 6× switch mecânico + soquetes hot-swap | Teclas de atalho |
| MCP23017 | Expansor I2C para as teclas, o knob e a rodinha |
| Encoder + knob (de um rádio de carro reaproveitado) | Volume e mute |
| Rodinha de scroll com clique (de um mouse reaproveitado) | Navegação entre telas |
| Microswitches (de mouses reaproveitados) | Botões laterais: mute do mic, modo, reset |

### ♻️ Peças reaproveitadas

Boa parte do hardware veio de eletrônicos que iam pro lixo:
- **Pods descartáveis**: as baterias 17350
- **Rádio de carro**: o encoder e o knob de volume
- **Mouses**: a rodinha de scroll e os microswitches

---

## 🗺️ Roadmap

- [x] Protótipo no Wokwi: relógio, clima, PC simulado, teclas, encoder, LED, GIF
- [x] Código separado em módulos
- [x] Agente do PC (CPU, GPU, RAM, temperaturas)
- [ ] **Fase 1:** placa real (driver ST77922 + touch), bateria
- [ ] **Fase 2:** agente do PC rodando na inicialização, troca automática de modo
- [ ] **Fase 3:** atalhos via USB HID, perfis por programa, música tocando agora
- [ ] **Fase 4:** GIFs pelo microSD, alertas sonoros, próxima reunião (Google Calendar)
- [ ] **Fase 5:** comandos de voz, sensores (temperatura, presença), página de configuração, OTA
- [ ] Case em impressão 3D

---

## 📄 Licença

MIT
