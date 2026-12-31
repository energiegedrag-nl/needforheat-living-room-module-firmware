# Klimaatmodule - veelgestelde vragen

## 1. Wat meet de klimaatmodule?

Elke 10 minuten:

- de CO₂-concentratie;
- de temperatuur;
- de luchtvochtigheid;
- hoeveel aangemelde smartphones thuis zijn (zie vraag 4).

Daarnaast de batterijspanning, om te zien hoe vol de batterij is.

## 2. Wat staat er op het scherm?

![het scherm met metingen](../assets/screen-measurements.jpg)

- **Bovenaan**: wifi, een meetlatje met de dag en tijd van de meting op het scherm, en de batterij:
  - balkjes: de module werkt op zijn batterij; hoe meer balkjes, hoe voller;
  - een bliksem: de module zit aan de USB-voeding;
  - een plusje: de BatteryBASE (de batterijhouder achter op de module) laadt de batterij op uit zijn AAA-batterijen. Dat duurt ongeveer 2 uur en gebeurt vanzelf, ongeveer eens per anderhalve dag.
- **Midden**: de CO₂-concentratie in ppm; daaronder temperatuur, luchtvochtigheid en het aantal aanwezigen.
- **Onderaan**: een wolkje met vinkje en de tijd waarop de laatste metingen zijn verstuurd. Een doorgestreept wolkje met *N metingen* betekent dat die metingen nog niet verstuurd zijn; de module bewaart ze en verstuurt ze later. Staat rechtsonder **AAA leeg**, dan zijn de AAA-batterijen in de BatteryBASE op; zie vraag 7.

Het scherm ververst bij elke meting, dus de getallen zijn hooguit 10 minuten oud.

## 3. Hoe koppel ik de module opnieuw met wifi?

Bijvoorbeeld bij een nieuwe router of een nieuw wifiwachtwoord:

1. Draai aan het wieltje aan de zijkant om het menu te openen (op de batterij: druk eerst kort op de aan/uit-knop, zie vraag 12), kies **Wifi opnieuw** en daarna **Ja, wifi vergeten**. (Werkt het scherm niet, houd dan eerst het wieltje 10 seconden ingedrukt: na twee piepjes start de module opnieuw en wordt het scherm volledig opnieuw getekend.)
2. De module start opnieuw en toont de QR-code met **Scan met app**.
3. Scan die QR-code in de NeedForHeat-app en volg de app.

Uw eerdere metingen blijven bewaard. Reageert het wieltje niet, zie dan vraag 12.

## 4. Hoe laat ik smartphones meetellen?

De module telt aanwezigen door te kijken welke aangemelde smartphones in de buurt zijn. Meld daarom aan het begin uw eigen smartphone en die van elke huisgenoot één keer aan; de telefoons van de buren tellen zo niet mee.

1. Draai aan het zwarte wieltje aan de zijkant om het menu te openen (op de batterij: druk eerst kort op de aan/uit-knop, zie vraag 12), kies **Smartphones** en druk het wieltje in. U ziet **SMARTPHONES:**.
2. Kies **+ toevoegen** en druk het wieltje in.
3. Ga op de smartphone naar **Instellingen > Bluetooth**, zet Bluetooth aan en tik op de naam die op het scherm van de module staat, bijvoorbeeld **NFH Slaapkamer**, zodra die in de lijst verschijnt. (Is er in de app nog geen kamer gekozen, dan is de naam **NeedForHeat_OK**.)
4. Een piep bevestigt de koppeling; de naam van de smartphone komt in de lijst op het scherm.

Lukt het niet meteen, probeer het dan nog een keer. Was de smartphone al eens met deze module gekoppeld, laat de smartphone die naam dan eerst vergeten bij de Bluetooth-instellingen.

**Hebt u meer modules?** Meld elke smartphone dan maar op één module aan. De modules geven de lijst aan elkaar door, ook als u een smartphone verwijdert. Aan de USB-voeding duurt dat meestal hooguit 20 minuten, op batterijen tot een halve dag. Staat een smartphone er na een dag nog niet bij, meld hem dan ook op die module aan. De lijst blijft in de modules bij u thuis en wordt nooit naar de server gestuurd.

Een smartphone verwijderen: blader met het wieltje naar de naam, druk in en bevestig. Met **terug** gaat u terug naar het menu; na 2 minuten zonder wieltje gaat de module vanzelf terug naar de metingen.

## 5. Moet Bluetooth aan blijven?

Ja, op de aangemelde smartphones de hele meetperiode. Verder hoeft u niets te doen: de smartphone blijft niet verbonden, de module ziet hem ook zo. Bluetooth kost tegenwoordig nauwelijks batterij.

Hoe dat werkt: de module stuurt af en toe een [Bluetooth-naamverzoek](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/src/presence_detection/README.md#general-info) naar de aangemelde smartphones.

## 6. Het scherm heeft lichte of donkere vlekken

Dat komt door zonlicht of fel licht op het e-inkscherm. Draai aan het wieltje om het menu te openen en kies **Scherm verversen**: het scherm wordt dan volledig opnieuw getekend. Reageert het scherm helemaal niet meer, houd het wieltje dan 10 seconden ingedrukt: na twee piepjes start de module opnieuw. Zit de module niet aan de voeding, zie dan eerst vraag 12.

## 7. Het scherm zegt *Batterij bijna leeg* of *laad nu op*

![het scherm bij een bijna lege batterij](../assets/screen-battery-low.jpg)

Vervang de 3 AAA-batterijen in de BatteryBASE (de batterijhouder achter op de module); de module meet gewoon verder. Een eigen USB-C-kabel met adapter aansluiten kan ook. Gebruikt u de module aan het stopcontact, dan is de kabel of de adapter los. Bij *Batterij leeg* heeft de module zichzelf uitgezet, om de batterij te beschermen. Vervang dan de AAA-batterijen en druk kort op de aan/uit-knop, of sluit de USB-voeding aan. Hoe vol de batterij is en hoe lang hij nog meegaat, ziet u in het menu onder **Batterij**. Wilt u een piep als de batterij bijna leeg is, zet dan in het menu **Batterijpiep** aan.

Staat er rechtsonder **AAA leeg**, zonder andere melding? Dan zijn de AAA-batterijen in de BatteryBASE op en laadt de BatteryBASE niet meer. De module werkt nog 4 tot 5 dagen op zijn eigen batterij; een dag voor die leeg is, vraagt het scherm *vervang AAA*. Vervang de AAA-batterijen wanneer het u uitkomt in die dagen; de module merkt dat zelf. Oplaadbare batterijen kunt u gewoon weer opladen: de BatteryBASE stopt op tijd, zodat ze niet beschadigen.

Hoe lang gaat de module mee zonder stopcontact? Dit zijn richttijden, gemeten in een woonkamer met 3 oplaadbare AAA-batterijen (IKEA LADDA) en naar beneden afgerond:

- Volle module met 3 volle oplaadbare AAA-batterijen: ongeveer 2 weken;
- Elke volgende volle set: ongeveer 9 dagen;
- Nadat **AAA leeg** op het scherm komt: nog 4 tot 5 dagen;
- Volle module zonder AAA-batterijen: ongeveer 6 dagen.

Oudere batterijen of slecht wifi-bereik kunnen dat korter maken. Voor gewone (alkaline) batterijen is het nog niet gemeten.

## 8. Het scherm toont weer de QR-code met *Scan met app*

De module is zijn koppeling kwijt, bijvoorbeeld na een wifi-reset (vraag 3) of omdat de onderzoeker hem heeft vrijgegeven. Staat er onderaan **Uit** en **Zet aan**, druk dan eerst kort op de aan/uit-knop; dan verschijnt de koppelcode. Scan die opnieuw in de app, of neem contact op als u dat niet verwachtte.

Een QR-code met **Info? Scan!** is geen koppelcode: dan staat de module uit (vraag 12).

## 9. Hoe kalibreer ik de CO₂-sensor?

Alleen als de onderzoeker daarom vraagt, vóór het koppelen, en één keer:

1. Leg de module buiten in de open lucht, zonder USB-kabel, terwijl het scherm de QR-code toont.
2. Houd het wieltje 5 seconden ingedrukt. Het scherm vraagt *Ligt de module buiten, in de open lucht?*
3. Draai het wieltje binnen 30 seconden omlaag. Na een piep meet de module minstens 8 minuten (hooguit een half uur); laat hem liggen tot het scherm *Gekalibreerd* meldt.

## 10. Wat staat er in het menu?

Draai het wieltje aan de zijkant omhoog of omlaag: het menu gaat open. Op de batterij drukt u eerst kort op de aan/uit-knop (vraag 12). Met omhoog en omlaag kiest u, met indrukken opent u:

- **Smartphones**: telefoons aanmelden of verwijderen (vraag 4).
- **Status**: naam en versie van de module, het wifinetwerk, wanneer er voor het laatst is verstuurd, hoeveel metingen nog wachten, en de CO₂-kalibratie.
- **Batterij**: spanning, lading, of de voeding is aangesloten en hoe lang de batterij nog meegaat. Met een BatteryBASE ook de spanning van de AAA-batterijen, hoeveel ze al hebben gegeven en of de BatteryBASE nu laadt.
- **Batterijpiep**: zet een piep aan of uit voor als de batterij bijna leeg is. De module piept dan bij elke meting drie keer kort, alleen tussen 8 en 21 uur, tot de batterij weer opgeladen wordt of leeg is. U moet dit bevestigen; bij aanzetten hoort u meteen hoe het klinkt.
- **Nu meten**: de module meet en verstuurt meteen, bijvoorbeeld na een wijziging van het wifinetwerk.
- **Scherm verversen**: tekent het scherm volledig opnieuw (vraag 6).
- **Info**: een QR-code naar deze handleiding.
- **Wifi opnieuw**: de module vergeet het wifinetwerk en toont de QR-code (vraag 3). U moet dit bevestigen.
- **Uitzetten**: de module zet zichzelf uit tot u kort op de aan/uit-knop drukt (vraag 13). U moet dit bevestigen.
- **Herstarten**: de module start opnieuw. U moet dit bevestigen.
- **terug**: terug naar de metingen. Dat gebeurt ook vanzelf, een halve minuut nadat u het wieltje voor het laatst gebruikte.

## 11. Waar vind ik technische informatie?

De broncode staat op GitHub: [needforheat-living-room-module-firmware](https://github.com/energiegedrag-nl/needforheat-living-room-module-firmware).

## 12. Het wieltje reageert niet

Tussen twee metingen slaapt de module of staat hij uit, om stroom te sparen. Het e-inkscherm houdt het laatste beeld vast, ook zonder stroom: de module lijkt wakker, ook als hij dat niet is. Wat u doet, hangt af van wat u ziet:

- **Het scherm toont de metingen en de USB-kabel met adapter zit erin.** De module slaapt tussen twee metingen. Draai het wieltje omhoog of omlaag: hij wordt wakker en het menu gaat open.
- **Het scherm toont de metingen, maar de USB-kabel zit er niet in** (of de adapter zit niet in het stopcontact). De module werkt op zijn batterij en staat tussen twee metingen uit; het wieltje kan hem dan niet aanzetten. Druk kort op de **aan/uit-knop aan de zijkant** (niet het wieltje): de module gaat aan en opent het menu.
- **Het scherm toont *Info? Scan!*, zonder *Uit* en *Zet aan*.** De module is uitgezet (vraag 13). Hij meet niet, ook niet aan de voeding, en het wieltje doet niets. Druk kort op de aan/uit-knop: de module gaat aan, opent het menu en meet weer elke 10 minuten.
- **Het scherm toont *Info? Scan!* met onderaan *Uit* en *Zet aan*.** De module is nog niet gekoppeld en staat uit. Druk kort op de aan/uit-knop en koppel hem met de app (vraag 8).

In het menu kiest u met omhoog en omlaag en drukt u het wieltje in om iets te openen. Zolang u het wieltje gebruikt, blijft de module wakker. Een halve minuut nadat u het voor het laatst gebruikte (in de lijst met smartphones 2 minuten) gaat hij terug naar de metingen en weer slapen, of op de batterij uit tot de volgende meting. De metingen gaan intussen gewoon door; **Nu meten** in het menu meet meteen.

De aan/uit-knop en de knop bovenop openen alleen het menu, ook als u ze lang ingedrukt houdt. Uitzetten en wifi opnieuw kiest u in het menu (vraag 13 en 3).

Reageert de module ook zo niet, controleer dan of de AAA-batterijen leeg zijn (vraag 7). Zit de module aan het stopcontact, trek de USB-kabel er dan even uit en steek hem terug. Helpt dat niet, neem dan contact op.

## 13. Hoe zet ik de module uit, en weer aan?

Normaal hoeft dat niet: de module zet zichzelf tussen twee metingen uit. Vraagt de onderzoeker u de module uit te zetten, bijvoorbeeld aan het eind van de meetperiode:

1. Open het menu: draai aan het wieltje (op de batterij: druk eerst kort op de **aan/uit-knop aan de zijkant**, zie vraag 12).
2. Kies **Uitzetten** en daarna **Ja, uitzetten**.
3. U hoort een lange piep en het scherm toont een QR-code met **Info? Scan!**: die leidt naar deze handleiding. De module meet en verstuurt nu niets meer, ook niet als de USB-kabel erin zit, en zet zichzelf ook niet meer aan voor de volgende meting. Het wieltje doet niets.

De metingen van voor het uitzetten blijven bewaard en worden verstuurd zodra de module weer aan staat.

Weer aanzetten: druk kort op de aan/uit-knop. De module gaat aan, opent het menu en meet weer elke 10 minuten. Voor de tijd dat hij uit stond, zijn er geen metingen.

## Andere vragen?

Neem contact op met de organisatie die uw meetcampagne uitvoert; de contactgegevens staan onder **Info** in de NeedForHeat-app.
