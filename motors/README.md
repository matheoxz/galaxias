# Controle simples de motores com potenciômetros e relés

Resumo
------
Este projeto usa um Arduino para ligar por um tempo definido dois relés, onde cada um é responsável por um motor. Dois potenciômetros conectados às entradas analógicas definem, individualmente, o tempo (em milissegundos) que cada motor fica ligado. O código lê os valores analógicos na inicialização, calcula dois tempos de atraso e aciona cada relé sequencialmente durante o tempo configurado.

Mapeamento de pinos
-------------------
- `7`  -> Saída digital que ativa o relé 1 (motor 1)
- `8`  -> Saída digital que ativa o relé 2 (motor 2)
- `A0` -> Potenciômetro 1 -> define o tempo (delay) para o pino digital `7` (Relé / Motor 1)
- `A1` -> Potenciômetro 2 -> define o tempo (delay) para o pino digital `8` (Relé / Motor 2)


Ligação elétrica (passo a passo)
--------------------------------
1. Potenciômetros:
	- Pot 1: terminal central -> `A0`; laterais -> `5V` e `GND`.
	- Pot 2: terminal central -> `A1`; laterais -> `5V` e `GND`.
2. Relés / Saídas digitais:
	- Relé 1 IN -> `D7` (pino digital 7)
	- Relé 2 IN -> `D8` (pino digital 8)
	- Relé VCC -> `5V` e GND -> `GND`

Esquema
-------
![Esquema de ligações](schema.jpg)