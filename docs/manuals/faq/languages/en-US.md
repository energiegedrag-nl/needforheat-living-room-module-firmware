# Climate module - frequently asked questions

## 1. What does the climate module measure?

Every 10 minutes:

- the CO₂ concentration;
- the temperature;
- the humidity;
- how many registered smartphones are at home (see question 4).

It also reports the battery voltage, to see how full the battery is.

## 2. What is on the screen?

![the screen with measurements](../assets/screen-measurements.jpg)

- **Top**: Wi-Fi, a small ruler with the day and time of the measurement on the screen, and the battery:
  - bars: the module runs on its battery; the more bars, the fuller;
  - a lightning bolt: the module is on USB power;
  - a plus: the BatteryBASE (the battery holder on the back of the module) is charging the battery from its AAA batteries. That takes about 2 hours and happens by itself, about every day and a half.
- **Middle**: the CO₂ concentration in ppm; below it temperature, humidity and the number of people present.
- **Bottom**: a cloud with a tick and the time the latest measurements were sent. A crossed-out cloud with *N metingen* means those measurements have not been sent yet; the module keeps them and sends them later. **AAA leeg** (AAA empty) at the bottom right means the AAA batteries in the BatteryBASE are empty; see question 7.

The screen refreshes with every measurement, so the numbers are at most 10 minutes old.

## 3. How do I connect the module to Wi-Fi again?

For example after a new router or a new Wi-Fi password:

1. Turn the dial on the side to open the menu (on battery: first briefly press the power button, see question 12), choose **Wifi opnieuw** and then **Ja, wifi vergeten**. (If the screen does not work, first hold the dial pressed for 10 seconds: after two beeps the module restarts and the screen is redrawn completely.)
2. The module restarts and shows the QR code with **Scan met app**.
3. Scan that QR code in the NeedForHeat app and follow the app.

Earlier measurements are kept. If the dial does not respond, see question 12.

## 4. How do I make smartphones count?

The module counts people by checking which registered smartphones are nearby. At the start, register your own smartphone and that of each housemate once; the neighbours' phones then do not count.

1. Turn the black dial on the side to open the menu (on battery: first briefly press the power button, see question 12), choose **Smartphones** and press the dial. You see **SMARTPHONES:**.
2. Choose **+ toevoegen** and press the dial.
3. On the smartphone, go to **Settings > Bluetooth**, switch Bluetooth on and tap the name that is on the screen of the module, for example **NFH Slaapkamer** (bedroom), as soon as it appears. (If no room was chosen in the app yet, the name is **NeedForHeat_OK**.)
4. A beep confirms the pairing; the smartphone's name appears in the list on the screen.

If it does not work at once, try again. Was the smartphone paired with this module before? Then first let the smartphone forget that name in its Bluetooth settings.

**Do you have more modules?** Register each smartphone on one module only. The modules pass the list on to each other, also when you remove a smartphone. On USB power this usually takes at most 20 minutes, on batteries up to half a day. If a smartphone is still missing after a day, register it on that module too. The list stays in the modules in your home and is never sent to the server.

To remove a smartphone: scroll to its name with the dial, press and confirm. **terug** goes back to the menu; after 2 minutes without using the dial the module returns to the measurements by itself.

## 5. Does Bluetooth have to stay on?

Yes, on the registered smartphones, for the whole measurement period. Nothing else is needed: the smartphone does not stay connected, the module sees it anyway. Bluetooth hardly uses any battery nowadays.

How it works: now and then the module sends a [Bluetooth name request](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/src/presence_detection/README.md#general-info) to the registered smartphones.

## 6. The screen has light or dark marks

That is caused by sunlight or bright light on the e-ink screen. Turn the dial to open the menu and choose **Scherm verversen**: the screen is then fully redrawn. If the screen does not respond at all, hold the dial pressed for 10 seconds: after two beeps the module restarts. If the module is not on power, see question 12 first.

## 7. The screen says *Batterij bijna leeg* or *laad nu op*

![the screen when the battery is almost empty](../assets/screen-battery-low.jpg)

Replace the 3 AAA batteries in the BatteryBASE (the battery holder on the back of the module); the module keeps measuring. Connecting a USB-C cable and adapter of your own also works. If you use the module on mains power, the cable or the adapter is loose. With *Batterij leeg* the module has switched itself off, to protect the battery. Then replace the AAA batteries and briefly press the power button, or connect USB power. The menu item **Batterij** shows how full the battery is and how long it will last. If you want a beep when the battery is nearly empty, switch on **Batterijpiep** in the menu.

Does the bottom right say **AAA leeg** (AAA empty), without another message? Then the AAA batteries in the BatteryBASE are empty and the BatteryBASE no longer charges. The module runs 4 to 5 more days on its own battery; a day before that is empty, the screen asks *vervang AAA* (replace AAA). Replace the AAA batteries when it suits you in those days; the module notices by itself. Rechargeable batteries can simply be recharged: the BatteryBASE stops in time, so they are not damaged.

How long does the module last without mains power? These are indications, measured in a living room with 3 rechargeable AAA batteries (IKEA LADDA) and rounded down:

- Fully charged module with 3 full rechargeable AAA batteries: about 2 weeks;
- Each following full set: about 9 days;
- After **AAA leeg** appears on the screen: 4 to 5 more days;
- Fully charged module without AAA batteries: about 6 days.

Older batteries or poor Wi-Fi reception can make that shorter. For ordinary (alkaline) batteries it has not been measured yet.

## 8. The screen shows the QR code with *Scan met app* again

The module has lost its pairing, for example after a Wi-Fi reset (question 3) or because the researcher released it. If **Uit** and **Zet aan** are shown at the bottom, first briefly press the power button; the pairing code then appears. Scan it again in the app, or contact us if you did not expect this.

A QR code with **Info? Scan!** is not a pairing code: then the module is off (question 12).

## 9. How do I calibrate the CO₂ sensor?

Only when the researcher asks for it, before pairing, and once:

1. Put the module outside in the open air, without the USB cable, while the screen shows the QR code.
2. Hold the dial pressed for 5 seconds. The screen asks *Ligt de module buiten, in de open lucht?*
3. Turn the dial down within 30 seconds. After a beep the module measures for at least 8 minutes (at most half an hour); leave it until the screen reports *Gekalibreerd*.

## 10. What is in the menu?

Turn the dial on the side up or down: the menu opens. On battery, first briefly press the power button (question 12). Turn up and down to choose, press to open:

- **Smartphones**: register or remove phones (question 4).
- **Status**: name and version of the module, the Wi-Fi network, when data was last sent, how many measurements are waiting, and the CO₂ calibration.
- **Batterij**: voltage, charge, whether power is connected and how long the battery will last. With a BatteryBASE also the voltage of the AAA batteries, how much they have given so far and whether the BatteryBASE is charging now.
- **Batterijpiep**: switches a beep on or off for when the battery is nearly empty. The module then beeps three short times at every measurement, only between 8:00 and 21:00, until the battery is charged again or empty. You have to confirm this; when you switch it on you hear at once what it sounds like.
- **Nu meten**: the module measures and sends at once, for example after a change of Wi-Fi network.
- **Scherm verversen**: redraws the screen completely (question 6).
- **Info**: a QR code to this manual.
- **Wifi opnieuw**: the module forgets the Wi-Fi network and shows the QR code (question 3). You have to confirm this.
- **Uitzetten**: the module switches itself off until you briefly press the power button (question 13). You have to confirm this.
- **Herstarten**: the module restarts. You have to confirm this.
- **terug**: back to the measurements. This also happens by itself, half a minute after you last used the dial.

## 11. Where can I find technical information?

The source code is on GitHub: [needforheat-living-room-module-firmware](https://github.com/energiegedrag-nl/needforheat-living-room-module-firmware).

## 12. The dial does not respond

Between two measurements the module sleeps or is switched off, to save power. The e-ink screen keeps its last image, also without power: the module looks awake, also when it is not. What to do depends on what you see:

- **The screen shows the measurements and the USB cable with adapter is connected.** The module sleeps between two measurements. Turn the dial up or down: it wakes up and the menu opens.
- **The screen shows the measurements, but the USB cable is not connected** (or the adapter is not in the socket). The module runs on its battery and is off between two measurements; the dial cannot switch it on. Briefly press the **power button on the side** (not the dial): the module switches on and opens the menu.
- **The screen shows *Info? Scan!*, without *Uit* and *Zet aan*.** The module has been switched off (question 13). It does not measure, not even on mains power, and the dial does nothing. Briefly press the power button: the module switches on, opens the menu and measures every 10 minutes again.
- **The screen shows *Info? Scan!* with *Uit* and *Zet aan* at the bottom.** The module has not been paired yet and is off. Briefly press the power button and pair it with the app (question 8).

In the menu, up and down choose and pressing the dial opens. The module stays awake while you use the dial. Half a minute after you last used it (2 minutes in the smartphones list) it returns to the measurements and goes back to sleep, or on battery switches off until the next measurement. The measurements carry on meanwhile; **Nu meten** in the menu measures at once.

The power button and the button on top only open the menu, also when you hold them. Switching off and connecting to Wi-Fi again are chosen in the menu (questions 13 and 3).

If the module still does not respond, check whether the AAA batteries are empty (question 7). If the module is on mains power, unplug the USB cable for a moment and plug it back in. If that does not help, please contact us.

## 13. How do I switch the module off, and on again?

Normally you do not need to: the module switches itself off between two measurements. If the researcher asks you to switch it off, for example at the end of the measurement period:

1. Open the menu: turn the dial (on battery: first briefly press the **power button on the side**, see question 12).
2. Choose **Uitzetten** and then **Ja, uitzetten**.
3. You hear a long beep and the screen shows a QR code with **Info? Scan!**: it leads to this manual. The module now measures and sends nothing, not even with the USB cable connected, and it no longer switches itself on for the next measurement. The dial does nothing.

Measurements from before switching off are kept and sent once the module is on again.

To switch it on again: briefly press the power button. The module switches on, opens the menu and measures every 10 minutes again. There are no measurements for the time it was off.

## Other questions?

Contact the organisation that runs your measurement campaign; the contact details are under **Info** in the NeedForHeat app.
