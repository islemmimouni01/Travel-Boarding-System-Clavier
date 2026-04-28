# Travel Boarding System - Version Clavier 4x4

## Description
Système de gestion d'embarquement avec clavier matriciel 4x4 pour saisie des IDs passagers.

## Fonctionnalités
- Saisie d'ID passager (0-9)
- Montée avec touche #
- Descente avec touche *
- 3 sièges maximum
- Détection des conflits de sièges (capteurs FSR)
- LEDs (verte = tout OK, rouge = problème)
- Buzzer (bip succès / bip erreur)
- Affichage LCD 16x2

## Matériel requis
| Composant | Quantité |
|-----------|----------|
| Arduino Uno | 1 |
| LCD I2C 16x2 | 1 |
| Clavier matriciel 4x4 | 1 |
| Potentiomètres (simulation FSR) | 3 |
| LED verte | 1 |
| LED rouge | 1 |
| Buzzer | 1 |
| Résistances 220Ω | 3 |

## Brochage
| Composant | Pin Arduino |
|-----------|-------------|
| LCD I2C SDA | A4 |
| LCD I2C SCL | A5 |
| Clavier lignes | 4,5,6,7 |
| Clavier colonnes | 8,9,10,11 |
| LED verte | 12 |
| LED rouge | 13 |
| Buzzer | A3 |
| Capteur S1 | A0 |
| Capteur S2 | A1 |
| Capteur S3 | A2 |

## Utilisation
1. Taper l'ID du passager (1, 2 ou 3)
2. Appuyer sur # pour monter
3. Appuyer sur * pour descendre
4. Le système vérifie automatiquement les conflits de sièges

## Auteur
Islem Mimouni

## Date
Avril 2026
