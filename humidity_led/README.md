
# Visualziação de condições climáticas com fita NeoPixel e DHT22

# Resumo

Este projeto controla uma fita NeoPixel (WS2812) a partir de um ESP32 lendo um sensor DHT22 (temperatura e humidade). 
O objetivo é criar uma visualização luminosa em forma de onda que reage à temperatura (cor) e à humidade (brilho).

## Código

- Inicializa a fita NeoPixel e o sensor DHT22.
- Lê temperatura (°C) e humidade (%) periodicamente.
- Calcula uma cor base a partir da temperatura: tons de azul para frio, transição azul→vermelho para temperaturas médias, e vermelho para quente.
- Calcula o brilho a partir da humidade (mais humidade = maior brilho).
- Aplica uma animação de "onda" que percorre os LEDs, modulando a intensidade localmente para criar um efeito dinâmico.
- Se a leitura do sensor falhar, exibe um padrão de erro (pisca vermelho) e tenta novamente.

## Esquema

![Esquema de ligações](schema.png)

## Configurações

- `#define LED_PIN 18`
	- Pino do da fita de LED.

- `#define DHT_PIN 21`
	- Pino do sensor DHT22.

	- Se usar outro pino físico no ESP32, mude esse valor para o número do pino escolhido.

- `#define NUM_LEDS 179`
	- Número total de LEDs na fita.
	- Ajuste este valor para corresponder ao comprimento real da sua fita;