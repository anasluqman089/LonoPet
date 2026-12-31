---
title: "LonoPet"
github: ""
description: "Its a custom tamagotchi"
created_at: "2026-12-26"
total_time: "2h 6m"
---

# December 28, 2026: Entry 1 - Planned Features & Schematics

_Hello everyone!_

LonoPet is a twist on the CircuitPet by CircuitMess. You can take care of your pet like Tamagotchi and you can also play game on it.

## Features

LonoPet uses the ESP32 S3 Wroom-1u N16R8 for the main microcontroller, a 2" LCD as the screen. 6 button (D-pad and AB button), a MPU6050, an adressable LED and a buzzer.

## Schematics

![](https://fabricate.hackclub-assets.com/54cda7bbd97d1e4d1df3fa67863b86448dcbc1c4d4e94216bf2b3e96ace59900/image-png/image.png)

It uses BQ24075RGT for battery charging and a AP2112K-3.3 will step it down to 3.3V, there is also a MAX17048G_T10 for battery monitoring.

**Total time spent: 36m**

# December 28, 2026: Entry 2 - PCB Design

_Hello everyone!_

I have routed the PCB. There are a lot of design with fun shape but thingking about how im gonna make the enclosure I decided just to make a normal rectangular PCB.

---
---

## Front Layer

![](https://fabricate.hackclub-assets.com/e0640fddceec25f6f2b71b9cb8c2775e56ccfe8dae925bffb8453c27166a9f53/image-png/image.png)

The front layer is the user Interface so ther is only buttons, LCD screen, LED and a buzzer. I want to make the buzzer on the back layer but I think putting it on front is better

---
---

## Back Layer

![](https://fabricate.hackclub-assets.com/75268c34d304510689705f5b90bc2de74048b207b850e803b2f6bc34b5c394bb/image-png/image.png)

The back layer contain all the IC, passives and debug buttons. As you can see most of the power section and IC is at the top while the bottom only have passives. There is also debug LED to make debugging easier. There is 3V3 and 5V (from USB-C)

---
---

![](https://fabricate.hackclub-assets.com/de98218d729061bf19341e3834482167863aae30b75785b3747beb836b0403d7/image-png/image.png)


That is all from me

**Total time spent: 48m**

# December 29, 2026: Entry 3 - Enclosure

_Hello everyone!_

Today I have finished with the enclosure! It has two part and is held using M2 Screw

## Enclosure

![](https://fabricate.hackclub-assets.com/deac1e9bfef49de9264cde19cabef609afb4b5bb101ebb8b5145dfa72d0efb08/image-png/image.png)

The total widht is 64.6mm, total height is 85.1mm and finally the total thickness (Part 1 + 2) is 17.1mm

---
---

## Part 1 

![](https://fabricate.hackclub-assets.com/3be82f824b7c4ceccc8ffe6be57c44fdac6fec2d077d8cc9b862a4b385bf98e4/image-png/image.png)

![](https://fabricate.hackclub-assets.com/d5966fa6d66e1bde4dd90beb521eb4e5f5e454b70ffb681f0cd787e885f3707d/image-png/image.png)

So there is 4x M2 screw slot that will hold the enclosure and PCB, a slot for the battery, an airway channel.

---
---

## Part 2 

![](https://fabricate.hackclub-assets.com/873a59ca7d3f44f6597d14434ce67bb3d14e48b234a650c8fc992b9d6aa8a16e/image-png/image.png)

![](https://fabricate.hackclub-assets.com/72d5b69bc728f75154c84ec748d6d80a1b9f2cd316dc8d08c4b292a02c3fe447/image-png/image.png)

Part 2 is use to protect the PCB and LCD screen from falling so it will not cracked.

---
---

**Total time spent: 42m**
