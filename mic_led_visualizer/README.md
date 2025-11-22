
# Visualizador de áudio com microfone INMP441 e tira de LEDs 

Visualizador de áudio para tira de LEDs endereçáveis usando um ESP32 e um microfone INMP441.

O código captura amostras do microfone via I2S, calcula a FFT (transformada rápida de Fourier) e mapeia bandas de frequência para faixas de LEDs na tira, colorindo cada faixa de acordo com a intensidade do som.

## Recursos principais

- Captura de áudio via I2S (microfone digital).
- FFT em tempo real para dividir o espectro em bandas.
- Visualização RGB por faixa (faixas de frequência → segmentos de LEDs).

## Configurações

- `NUM_LEDS = 1200` — número total de LEDs na tira
- `BANDS = 400` — número de bandas de frequência usadas para mapear as LEDs
- `SAMPLE_RATE = 16000` — taxa de amostragem em Hz, a frequência máxima capturada será metade disso (8000 Hz), o microfone pode não suportar taxas altas;
- `SAMPLE_BUFFER_SIZE = 2048` — tamanho do buffer de amostras 
- `LED_PIN = GPIO_NUM_18` — pino GPIO do ESP32 conectado ao sinal da tira de LEDs.

Pinagem do microfone INMP441:
- `SCK` -> 26
- `WS`  -> 22
- `SD`  -> 21
- `VCC` -> 3.3V
- `GND` & `L/R` -> GND

## Esquema

![Esquema de ligações](schema.png)