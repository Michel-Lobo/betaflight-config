# Conexões do ESP32-S3 Super Mini

Ligações usadas pelo [config.h](config.h) desta placa. No Betaflight, `PAn` é o GPIO`n` (por exemplo, `PA10` = GPIO10).

> **Esta placa ainda não está pronta para voo.** O bloqueio de armar `LOAD` continua ativo. Veja [Estado dos testes](#estado-dos-testes).

> **Barômetro sem resposta?** Confira o fio **CSB → GPIO3** e se o módulo é mesmo uma GY-91 (tem o BMP280). Com o CSB solto, o chip responde `0x00` e o Betaflight não o detecta. Faça os testes de bancada **sem hélices**.

## Tabela de conexões

| Módulo | Pino do módulo | Pino do ESP32-S3 | Local | Função |
|---|---|---|---|---|
| **GY-91** | 3V3 | 3V3 | Borda | Alimentação (ou VIN no 5V; use só um dos dois) |
| | GND | GND | Borda | Terra |
| | SCL | GPIO12 | Borda | SPI0 SCK |
| | SDA | GPIO11 | Borda | SPI0 MOSI |
| | SDO/SAO | GPIO13 | Borda | SPI0 MISO |
| | NCS | GPIO10 | Borda | CS do giroscópio/acelerômetro |
| | CSB | GPIO3 | Borda | CS do barômetro BMP280 |
| **Receptor ELRS** (CRSF) | 5V | 5V | Borda | Alimentação |
| | GND | GND | Borda | Terra |
| | TX | RX (GPIO44) | Borda | UART0 RX |
| | RX | TX (GPIO43) | Borda | UART0 TX (telemetria) |
| **GPS** | VCC | 5V | Borda | Alimentação (confira a tensão do seu módulo) |
| | GND | GND | Borda | Terra |
| | TX | GPIO9 | Borda | UART2 RX |
| | RX | GPIO8 | Borda | UART2 TX |
| | SDA / SCL | Não ligar | – | Bússola sem suporte nesta placa |
| **ESC 1** | Sinal | GPIO4 | Borda | Motor 1: traseiro direito |
| **ESC 2** | Sinal | GPIO5 | Borda | Motor 2: dianteiro direito |
| **ESC 3** | Sinal | GPIO6 | Borda | Motor 3: traseiro esquerdo |
| **ESC 4** | Sinal | GPIO7 | Borda | Motor 4: dianteiro esquerdo |
| **ESCs 1 a 4** | GND | GND | Borda | Terra comum, obrigatório |
| **BEC/regulador de 5 V** | 5V | 5V | Borda | Alimentação da placa |
| | GND | GND | Borda | Terra |
| **Divisor da bateria** (10k/1k) | Ponto central | GPIO1 | Borda | Tensão da bateria (máx. 3,3 V no pino) |
| | Terra | GND | Borda | Terra |
| **Sensor de corrente** (opcional) | Saída analógica | GPIO2 | Borda | Corrente (máx. 3,3 V no pino) |
| | GND | GND | Borda | Terra |
| **Buzzer ativo de 5 V** (opcional) | Via transistor NPN | GPIO21 | Pad inferior | Beeper (não ligar direto no pino) |

As posições dos motores seguem o padrão Quad X do Betaflight, com o drone visto de cima e a frente para cima.

## Circuitos auxiliares

### Divisor de tensão da bateria

**Nunca ligue a bateria direto no GPIO1 nem no pino 5V.**

```
Bateria + ──[ 10 kΩ ]──┬── GPIO1
                       │
                    [ 1 kΩ ]
                       │
Bateria − ─────────────┴── GND
```

O divisor reduz a tensão 11 vezes, o que corresponde a `vbat_scale = 110`. Uma bateria 6S cheia (25,2 V) resulta em cerca de 2,3 V no pino. Calibre com um multímetro antes de confiar na leitura.

### Buzzer

```
5V ────── (+) buzzer (−) ────── coletor
GPIO21 ──[ 1 kΩ ]────────────── base      NPN
GND ─────────────────────────── emissor
```

## Cuidados

- **TX e RX são cruzados:** o TX do módulo vai no RX da placa, e o RX do módulo vai no TX da placa.
- **Terra comum:** todos os módulos, os ESCs e a bateria precisam compartilhar o GND.
- **Sinais de 3,3 V:** os GPIOs não toleram 5 V. Confira o nível do TX do receptor e do GPS, mesmo que eles sejam alimentados com 5 V.
- **USB e BEC:** evite ligar os dois ao mesmo tempo. Não foi confirmado se a placa tem proteção entre eles.
- **ESCs:** as ligações acima são para ESCs brushless, e o protocolo padrão é PWM. Motores brushed precisam de um circuito com MOSFET e de outra configuração.

## Outros pinos

| Pino | Situação |
|---|---|
| GPIO17 (TX) / GPIO18 (RX) | UART1 livre, nos pads inferiores |
| GPIO48 | LED RGB da própria placa |
| GPIO19 / GPIO20 | USB nativo, não usar |
| GPIO0, GPIO45, GPIO46 | Pinos de inicialização (strapping), evitar |
| GPIO39 a GPIO42 | Reservados para JTAG |

## Estado dos testes

Última verificação no hardware: 04/12/2026.

| Item | Estado |
|---|---|
| USB e CLI | Funcionando |
| Giroscópio/acelerômetro | Detectado como MPU6500, a cerca de 8 kHz |
| Barômetro BMP280 | Detectado e lendo; altitude oscilando cerca de 25 cm com a placa parada. Resposta a mudanças de altura não testada |
| Armar | **Bloqueado por `LOAD`**, causa desconhecida; não voar |
| ELRS, GPS e motores | Configurados, não testados com os módulos ligados |
| Tensão da bateria | Configurada, não testada com o divisor |
| Sensor de corrente e buzzer | Configurados, não testados |
