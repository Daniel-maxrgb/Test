# Ultimate Console

[Português](README.md) | [English](README.en.md) | [Français](README.fr.md)

Pequeno jogo em C++ para Arduino Uno, feito e testado no Wokwi. O projeto tem dois modos: **Game**, em que você move o personagem para pegar estrelas, e **Radar**, que mostra a distância medida pelo sensor ultrassônico.

[Simular no Wokwi](https://wokwi.com/projects/483063651347257345)

## Como jogar

- Mova o joystick para a esquerda ou direita para mover o personagem.
- Mova o joystick para cima ou para baixo para trocar entre as duas linhas do LCD.
- Pressione o botão do joystick para alternar entre Game e Radar.
- No modo Game, pegue a estrela para aumentar os pontos. A pontuação aparece brevemente no LCD e também no Monitor Serial.
- No modo Radar, a distância aparece em centímetros. A leitura é atualizada a cada 200 ms.

## Componentes

- Arduino Uno
- LCD 1602
- Joystick analógico
- Sensor ultrassônico HC-SR04

## Ligações

| Componente | Pino do componente | Arduino Uno |
| --- | --- | --- |
| LCD 1602 | RS | 12 |
| LCD 1602 | E | 11 |
| LCD 1602 | D4 | 5 |
| LCD 1602 | D5 | 4 |
| LCD 1602 | D6 | 3 |
| LCD 1602 | D7 | 2 |
| LCD 1602 | VSS, RW, V0 | GND |
| LCD 1602 | VDD, A | 5V |
| LCD 1602 | K | GND |
| Joystick | HORZ | A0 |
| Joystick | VERT | A1 |
| Joystick | SEL | A2 |
| Joystick | VCC | 5V |
| Joystick | GND | GND |
| HC-SR04 | TRIG | 8 |
| HC-SR04 | ECHO | 9 |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |

## Executar

1. Abra o link do Wokwi e clique em **Start Simulation**.
2. Use o joystick virtual para jogar e pressione o botão para mudar de modo.
3. Para ver a pontuação e as leituras do radar, abra o Monitor Serial em 9600 baud.

A biblioteca `LiquidCrystal` é usada para controlar o LCD. O Wokwi carrega a biblioteca listada em `libraries.txt` automaticamente.
