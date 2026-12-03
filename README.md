# 🚗 RC-CAR — Système de pilotage embarqué sans fil

**Développement d'une voiture télécommandée pilotée par Wi-Fi à l'aide d'un ESP32-C3.**

## 🎯 Présentation du projet

RC-CAR est un projet personnel de conception et de développement d'un système de pilotage embarqué. Il repose sur un microcontrôleur **ESP32-C3 LOLIN C3 Mini**, chargé d'héberger une interface de commande accessible depuis un navigateur web.

L'objectif est de mettre en œuvre une communication sans fil entre une interface utilisateur et un système électronique embarqué, afin de contrôler électroniquement la direction d'un véhicule.

Ce projet mobilise plusieurs domaines : programmation embarquée en C++, communication réseau, développement web et intégration de composants électroniques.

## ⚡ Fonctionnalités développées

- 📡 **Communication Wi-Fi autonome :** création d'un point d'accès directement depuis le microcontrôleur.
- 🎮 **Interface de commande web :** développement d'un joystick tactile pour piloter la direction.
- 🔄 **Communication WebSocket :** transmission périodique des commandes entre l'interface et l'ESP32.
- ⚙️ **Commande d'un servomoteur :** conversion des commandes reçues en positions angulaires.
- 🎯 **Calibration du servo :** définition du point neutre et ajustement des limites de fonctionnement.
- 🛡️ **Limitation logicielle :** encadrement de la course du servomoteur afin de limiter les contraintes mécaniques.

## 🧰 Architecture matérielle

| Composant | Rôle |
|---|---|
| ESP32-C3 LOLIN C3 Mini | Unité de traitement et de communication |
| Servomoteur | Actionnement de la direction |
| Châssis RC | Structure mécanique du véhicule |
| Alimentation | Alimentation du système électronique |

## 💻 Environnement technique

| Domaine | Technologies |
|---|---|
| Programmation embarquée | C++ |
| Microcontrôleur | ESP32-C3 |
| Framework | Arduino |
| Environnement de développement | PlatformIO |
| Communication sans fil | Wi-Fi |
| Communication temps réel | WebSocket |
| Interface utilisateur | HTML, CSS, JavaScript |
| Actionnement | Servomoteur |

## 🏗️ Architecture logicielle

Le système repose sur une architecture composée de trois éléments principaux :

**1. Interface utilisateur**

Une interface web permet de transmettre les commandes de direction à l'aide d'un joystick tactile. Les commandes sont envoyées périodiquement au microcontrôleur.

**2. Communication réseau**

L'ESP32-C3 fonctionne en point d'accès Wi-Fi et héberge deux services :
- Un serveur HTTP pour fournir l'interface web.
- Un serveur WebSocket pour recevoir les commandes de pilotage.

**3. Traitement embarqué**

Le firmware interprète les valeurs reçues, les convertit en consignes angulaires et commande le servomoteur. Une calibration logicielle définit le point central ainsi que les limites de direction.

## 📊 Paramètres techniques

| Paramètre | Configuration |
|---|---|
| Microcontrôleur | ESP32-C3 |
| Carte | LOLIN C3 Mini |
| Réseau Wi-Fi | CAR-RC |
| Adresse IP locale | 192.168.4.1 |
| Serveur HTTP | Port 80 |
| Serveur WebSocket | Port 81 |
| Commande du servo | GPIO 3 |
| Fréquence d'envoi des commandes | 20 Hz |
| Position centrale du servo | 90° |
| Limites de direction | 80° à 100° |

## 📁 Organisation du code

```text
RC-CAR/
├── include/
├── lib/
├── src/
│   └── main.cpp
├── test/
└── platformio.ini
```

## 🧠 Compétences mises en œuvre

- Développement de firmware en C++.
- Programmation de microcontrôleurs ESP32.
- Mise en place d'une communication Wi-Fi.
- Utilisation du protocole WebSocket.
- Développement d'une interface web embarquée.
- Pilotage de composants électroniques.
- Gestion de paramètres et de limites de fonctionnement.
- Intégration logicielle et matérielle.

---

**Projet personnel — Systèmes embarqués · C++ · ESP32 · IoT · Communication sans fil**
