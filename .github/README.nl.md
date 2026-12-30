# FF XIII-2 recomp

**Final Fantasy XIII-2 op de Nintendo Switch 2** · versie 1.1 · door recomp-nx, RAMIEL en wesleyxdz

*[English](README.md)*

**[FNXF XIII-2](https://github.com/recomp-nx/fnxf_xiii-2) van recomp-nx** gecombineerd met de Switch 2-laag van
**[Gungnir](https://github.com/RAM-1EL/gungnir) van RAMIEL**: de Xbox 360-versie van Final Fantasy XIII-2, omgezet naar native
ARM64-code, op de Switch 2 onder [kaiHEN](https://github.com/ouncebrew/kaihen).

> [!WARNING]
> **Dit is de eerste release. Reken op fouten.** Hij is getest door één persoon, op één console, en alleen in het eerste deel van de game.
> - De game kan **crashen, vastlopen of niet verder laden**, ook op plekken waar het eerder goed ging.
> - Je kunt **beeld- of geluidsfouten, vertragingen en haperingen** tegenkomen. **Cutscenes kunnen haperen en tearing hebben** (een
>   horizontale breuk in het beeld).
> - Latere gebieden, DLC en de hele game uitspelen zijn **niet getest**. Je kunt vast komen te zitten.
> - **Sla vaak op, in meer dan één slot**, en kopieer `/switch/fnxf_xiii-2/User/` af en toe naar je pc. Een save kan verloren of stuk gaan.
> - Gaat er iets mis? Kopieer `boot.txt`, `log` en `logs` **voordat je de game opnieuw start**, en open hier een issue. Meld het niet bij
>   recomp-nx of RAMIEL. Dit is een hobbyproject: een oplossing kan even duren of uitblijven.

> **Dit project staat op de schouders van twee andere.** recomp-nx heeft de game omgezet en op de Switch laten draaien.
> RAMIEL heeft uitgezocht hoe zo'n port op de Switch 2 werkt. Hier zijn die twee samengevoegd en passend gemaakt. Vind je
> het mooi, geef dan *hun* projecten een ster.
>
> Dit is een zelfstandig project met een eigen naam, *FF XIII-2 recomp*. FNXF XIII-2 en Gungnir zijn de namen van hun projecten. Zij hebben
> deze versie niet gemaakt, nagekeken of goedgekeurd en zijn er niet verantwoordelijk voor. Willen recomp-nx, RAMIEL of iemand anders uit
> de dankwoorden iets anders zien, open dan een issue; dan passen we het aan.

> **Er zijn geen gamebestanden inbegrepen. Gebruik je eigen game.** Je hebt je **eigen**, legaal verkregen Xbox 360-exemplaar van Final Fantasy
> XIII-2 nodig, met Title Update 6. Hier en in de repo's waar deze pagina naar linkt staan geen gamebestanden, en er is geen NRO: je bouwt
> je eigen versie van je eigen exemplaar. Wij steunen geen piraterij: vraag hier niet om gamebestanden, iso's of NRO's, deel ze niet en
> plaats er geen links naar.

> **Experimenteel, op eigen risico.** Homebrew op de Switch 2 is onofficieel en kan je console beschadigen of een ban
> opleveren. Er is geen enkele garantie.

## Stand

**Versie 1.1, 31 december 2026: een stuk sneller** ([wat er is veranderd](../CHANGELOG.md), Engels). Getest door één persoon op één console:

- **Werkt:** opstarten, menu, shaders maken, titelscherm, New Game, opslaan en laden, beeld en kleuren. Ook de baas Gogmagog
  is zonder problemen verslagen.
- **Snelheid:** 60 fps in het begin van de game, op de tv, met een paar kleine drops. In de regen van Bresha Ruins ongeveer 48-58 fps
  (1.0: ongeveer 38-42). Nog geen vaste 60 fps overal. Ook het strand met Serah loopt soepel, volgens FNXF XIII-2 de zwaarste
  plek voor de processor.
- **Getest met:** Switch 2-firmware 23.0.1, [Civ-Autoloader](https://github.com/SeanHeuc/civ-autoloader) 1.5 en
  [kaiHEN](https://github.com/SeanHeuc/kaihen/releases/tag/20261208.1) 20261208.1 (de fork van SeanHeuc). Andere versies zijn niet geprobeerd.
- **Nog niet gemeld:** gebieden na Bresha Ruins, DLC en de hele game uitspelen.

## Zo maak je hem zelf

1. Download deze repo (**Code**, dan **Download ZIP**) en pak hem uit.
2. Zet **je eigen** `.iso` en Title Update 6 in de map `put-your-game-here`.
3. Installeer en start [Docker Desktop](https://www.docker.com/products/docker-desktop/) en dubbelklik op **`build-with-docker.bat`**
   (Linux: `./build-with-docker.sh`).
4. Kopieer de map `switch` uit `for-your-sd-card` naar je SD-kaart.
5. Bij de eerste start maakt de game eenmalig alle shaders. Op een snelle **microSD Express-kaart**, het type voor de Switch 2, duurt dat
   **gemiddeld ongeveer 20 minuten**. Op een oudere, tragere SD-kaart kan het langer duren en kan ook de game zelf minder goed draaien. Laat de console aan de lader.

**[INSTRUCTIONS.txt](../INSTRUCTIONS.txt)** legt elke stap uit, met de volledige mappenstructuur (Engels). Versie 1.1 zelf is gebouwd en gespeeld,
maar de bouwdoos van 1.1 wordt nog van begin tot eind getest; stopt hij, open dan een issue met de laatste regels. Bij 1.0 is de bouwdoos van begin
tot eind gedraaid, en de game die eruit kwam is op een Switch 2 gespeeld. Ook de route met de hand is getest. Liever alles met de hand? Dat staat op
de [Engelse pagina](README.md#by-hand-what-you-need).

**Geteste instellingen (docked, op de tv):** Frame interval 1, resolutie 1920x1080, dynamic resolution 70%, MSAA 2x en FSR 1. Voor handheld
raden we hetzelfde aan op 1280x720; dat is nog niet getest. Houd A, L of R ingedrukt bij het starten voor het menu. **L3 + R3** toont de fps.

## Je saves veiligstellen en meenemen

Al je saves staan in één map: **`/switch/fnxf_xiii-2/User/`** op de SD-kaart. Saves uit 1.0 werken in 1.1.

**Back-up maken (doe dit eerst):** sluit de game, zet de console uit en doe de SD-kaart in je pc (of gebruik FTP). Kopieer de **hele** map
`User` naar je pc, met alles erin, en zet de datum in de naam. Controleer of er evenveel bestanden in staan.

**Bijwerken naar een nieuwe versie:** vervang alleen `/switch/fnxf_xiii-2/fnxf_xiii-2.nro`. Laat `User/`, `shaders/`, `assets/` en
`fnxf_xiii_2_settings.ini` staan. **Verwijder of vervang nooit de hele map `fnxf_xiii-2`:** je saves zitten erin. Op een Mac vervangt slepen de hele map.

**Nieuwe map of andere SD-kaart:** zet de nieuwe versie klaar, maar start hem nog niet. Kopieer je map `User` naar `/switch/fnxf_xiii-2/`
(dus niet `User/User/`). Neem `fnxf_xiii_2_settings.ini` mee als je je instellingen wilt houden.

**Back-up terugzetten:** sluit de game, hernoem de map `User` op de kaart (bewaar hem tot je weet dat de back-up werkt) en kopieer je back-up
ernaast onder de naam `User`.

**Crash?** Start niet opnieuw voordat je `boot.txt`, `log` en `logs` hebt gekopieerd, en open hier een issue.

## Hoe het is gemaakt

De hele port, van idee tot eerste gevecht, is in één nacht gemaakt: 29 december 2026.

**Het idee.** Gungnir draaide Final Fantasy XIII vlekkeloos op de Switch 2. Deel twee bestond alleen voor de gewone Switch, waar de maker
zelf 10 tot 20 fps mat op de zwaarste plekken. Het plan paste in één zin: *combineer FNXF XIII-2 met Gungnir, met alles wat Gungnir goed
doet*.

**Waarom het kon.** Gungnir is de port van deel één plus 32 commits voor de Switch 2. FNXF XIII-2 is van dezelfde maker en komt uit
dezelfde code. Het lastige is dat het twee verschillende games zijn: elke functie en elke thread heeft in deel twee een ander adres.

**Het samenvoegen.** Git voegde bijna alle 112 aangepaste bestanden (ongeveer 5.000 regels) vanzelf samen. Acht bestanden botsten. Daar is
de code van deze game behouden en alleen het Switch 2-deel van Gungnir overgenomen. Daarna is elke nieuwe regel nagezocht op adressen van
de verkeerde game. Er bleek zelfs nog een adres uit Metal Gear Rising in te zitten, waar Gungnirs laag ooit begon.

**De code die Gungnir niet kende.** Daar zat het echte werk:
- **Geheugen:** de Xbox 360 ziet hetzelfde geheugen op meerdere adressen. Op de Switch 2 kan dat niet, dus moeten die adressen worden
  omgerekend. Dat is op 106 plekken aangepast en regel voor regel nagelezen.
- **Threads:** Gungnirs verdeling over zes cores, toegepast op de threads van deze game.
- **Geheugenpool en beelduitvoer:** twee onderdelen die alleen bij de gewone Switch passen, staan uit.
- **Losse programmadelen:** deel twee laadt tijdens het spelen stukken code in, allemaal op hetzelfde adres. Die laadcode is apart nagekeken.

**De controle.** Een tweede AI (Codex) keek de samenvoeging in drie rondes na en vond twee gemiste adressen, die ook in de originele code
staan. Ze zijn hier opgelost.

**Drie builds.** Bij de eerste lukten 840 van de 845 stappen; vijf bestanden misten dezelfde regel. Bij de tweede compileerde alles, maar miste
de linker twee namen. De derde gaf een NRO van 66 MB, die door Gungnirs veiligheidscontrole kwam.

**De eerste start.** Meestal zie je dan een zwart scherm. Nu kwam het menu, daarna de shaders, en toen het titelscherm. New Game startte en de teller
gaf **60 FPS, 16,7 ms** aan. De echte proef was het strand van New Bodhum, de plek waar FNXF XIII-2 zelf voor waarschuwt. Ook dat liep soepel. Het
eerste gevecht had een paar heel korte vertragingen door nieuwe shaders, net als bij Gungnir.

**Wat nog kan komen:** een vaste 60 fps op de zwaarste plekken, completere shaderlijsten, en de rest van de game testen.

## De samenvoeging zelf nabouwen

De code in deze repo is al samengevoegd; om te spelen heb je dit niet nodig. Wil je het werk controleren of hetzelfde met een andere game
doen, dan maakt één script de code opnieuw uit de drie originele projecten en vergelijkt elk bestand:

```
switch2/merge/reproduce.sh
```

Wat het doet: de drie projecten ophalen, de namen gelijk maken, samenvoegen met git en daarna
[`hand-changes.patch`](../switch2/merge/hand-changes.patch) toepassen, met alles wat met de hand is gedaan. De
[Engelse pagina](README.md#rebuild-the-merge-yourself) legt elke wijziging uit, en hoe je dit bij een andere game aanpakt.

## Met dank aan

- **[recomp-nx](https://github.com/recomp-nx)** voor FNXF XIII en FNXF XIII-2.
- **[RAMIEL (RAM-1EL)](https://github.com/RAM-1EL)** voor Gungnir en Murasama.
- Pyro1992, fincs, PalindromicBreadLoaf, ouncebrew, masterspike52, ChanseyIsTheBest, StevenSND, tuancapoo, hedge-dev, renderbag,
  de teams van ReXGlue, Xenia en devkitPro, en de CosmoFF-groep.

De volledige lijst staat op de [Engelse pagina](README.md#credits). Mist er iemand? Open dan een issue.

Samengevoegd door [wesleyxdz](https://github.com/wesleyxdz): idee, regie en testen. De code is geschreven met Claude (Anthropic) en nagekeken met
Codex (OpenAI). Licentie: GPL-3.0, net als FNXF XIII-2 en Gungnir.

*Een onofficieel fanproject, zonder band met of goedkeuring van SQUARE ENIX, Microsoft of Nintendo. Er zijn geen gamebestanden inbegrepen.
FINAL FANTASY XIII-2 is © SQUARE ENIX. Alle merken zijn van hun eigenaren.*
