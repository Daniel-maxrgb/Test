# Ultimate Console

[Português](README.md) | [English](README.en.md) | [Français](README.fr.md)

Un petit jeu en C++ pour Arduino Uno, créé et testé dans Wokwi. Il propose deux modes : **Game**, où vous déplacez un personnage pour attraper des étoiles, et **Radar**, qui affiche la distance mesurée par le capteur à ultrasons.

[Lancer la simulation Wokwi](https://wokwi.com/projects/483063651347257345)

## Comment jouer

- Déplacez le joystick vers la gauche ou la droite pour déplacer le personnage.
- Poussez-le vers le haut ou le bas pour passer d’une ligne à l’autre de l’écran LCD.
- Appuyez sur le bouton du joystick pour passer du mode Game au mode Radar et inversement.
- En mode Game, attrapez l’étoile pour augmenter votre score. Le score s’affiche brièvement sur l’écran LCD et apparaît aussi dans le moniteur série.
- En mode Radar, la distance mesurée s’affiche en centimètres et est mise à jour toutes les 200 ms.

## Composants

- Arduino Uno
- Écran LCD 16 × 2
- Joystick analogique
- Capteur à ultrasons HC-SR04

## Câblage

| Composant | Broche du composant | Arduino Uno |
| --- | --- | --- |
| Écran LCD 16 × 2 | RS | 12 |
| Écran LCD 16 × 2 | E | 11 |
| Écran LCD 16 × 2 | D4 | 5 |
| Écran LCD 16 × 2 | D5 | 4 |
| Écran LCD 16 × 2 | D6 | 3 |
| Écran LCD 16 × 2 | D7 | 2 |
| Écran LCD 16 × 2 | VSS, RW, V0 | GND |
| Écran LCD 16 × 2 | VDD, A | 5V |
| Écran LCD 16 × 2 | K | GND |
| Joystick | HORZ | A0 |
| Joystick | VERT | A1 |
| Joystick | SEL | A2 |
| Joystick | VCC | 5V |
| Joystick | GND | GND |
| HC-SR04 | TRIG | 8 |
| HC-SR04 | ECHO | 9 |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |

## Lancer le projet

1. Ouvrez le lien Wokwi et cliquez sur **Start Simulation**.
2. Utilisez le joystick virtuel pour jouer et appuyez sur son bouton pour changer de mode.
3. Pour voir le score et les mesures du radar, ouvrez le moniteur série à 9600 bauds.

Le projet utilise la bibliothèque `LiquidCrystal` pour contrôler l’écran LCD. Wokwi charge automatiquement la bibliothèque indiquée dans `libraries.txt`.
