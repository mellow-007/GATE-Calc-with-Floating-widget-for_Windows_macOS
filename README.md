# GATE Calculator with Floating Widget

**Floating GATE Calculator** is an virtual scientific calculator for GATE practice, built as
a native app for Windows and macOS. It works offline, with nothing to install.

Keep it above your notes, PDFs or mock tests with **Always on top**, or minimise it into a small
**floating widget** that you can drag anywhere. Your current calculation is still there when you bring it back.
You can also make the calculator and the widget see-through with separate **opacity sliders**.

Input is by mouse only, to build the habit of using an on-screen calculator.

**New: the 2027 design**, matching the wider calculator in the GATE 2027 mock test. The classic design is still available.

### [⬇ Windows, 2027 design](https://github.com/mellow-007/GATE-calculator-with-Floating-widget_.EXE/raw/main/GATE-Calculator-2027.exe)
### [⬇ Mac, 2027 design](https://github.com/mellow-007/GATE-calculator-with-Floating-widget_.EXE/raw/main/GATE-Calculator-2027-mac.zip)
Classic design: [Windows](https://github.com/mellow-007/GATE-calculator-with-Floating-widget_.EXE/raw/main/GATE-Calculator.exe) · [Mac](https://github.com/mellow-007/GATE-calculator-with-Floating-widget_.EXE/raw/main/GATE-Calculator-mac.zip)

> **Notice for Mac users:** the Mac version is new and has not been fully tested.
>
> **Tested automatically:** it builds for Apple silicon and Intel, and the calculation and control logic tests pass on both.
>
> **Not tested by hand on a real Mac:** clicking, dragging, the floating widget, Help scrolling, opacity, Always on top,
> saved settings, the first-launch security prompt, launching on Intel and older macOS versions.
>
> 

<p align="center"><img src="docs/calculator.png" alt="GATE Calculator" width="600"></p>

## Run it on Windows
1. Download `GATE-Calculator-2027.exe` (or the classic `GATE-Calculator.exe`) using the link at the top.
2. Double-click it. There is nothing to install.

For 64-bit Windows 10 or 11. The app is not code-signed, so SmartScreen may warn you the first time
(**More info**, then **Run anyway**). Do that only if you trust where you downloaded it from.

Use the mouse: the keyboard is disabled, as in the original. Press **C** before a new calculation.

## Run it on a Mac
1. Download the Mac zip for the design you want using the link at the top and unzip it.
2. Open **GATE Calculator**. You can move it to Applications first.
3. The app is not notarised by Apple, so macOS may block it. open
   **System Settings → Privacy & Security** and click **Open Anyway**.

For macOS 13.3 or newer. Always on top and opacity settings are saved. To remove it, delete the app.

## Calculations
<img src="docs/arithmetic.png" alt="Brackets and arithmetic" width="500">

## Floating widget
Press minimise and the calculator shrinks to a small bar you can drag anywhere. Press maximise to
bring it back with your calculation still there. **X** closes the app.

<img src="docs/floating-widget.png" alt="Floating widget" width="200">

## Opacity sliders
Open **Help** and turn on **Adjust opacity** to see your notes through the window.

<img src="docs/opacity.png" alt="Opacity switch and sliders on the Help page" width="500">

- **Calculator** sets the opacity of the full window, including the Help page, and changes it as you drag.
- **Widget** sets the opacity of the floating widget, and applies when you minimise.
- Both range from 30% to 100%. The switch is off by default, which keeps both at 100%.
- Turning the switch off keeps your slider values for next time.

## Help and settings
<table>
<tr>
<td width="50%" valign="top"><img src="docs/help.png" alt="Help"><br><b>Help</b><br>Press Help for the instructions, Back to return</td>
<td width="50%" valign="top"><img src="docs/always-on-top.png" alt="Always on top"><br><b>Always on top</b><br>The switch at the top of Help. Off by default; keeps the calculator above other windows</td>
</tr>
</table>

The app remembers its position, the Always on top choice and the opacity settings in `%APPDATA%\GATECalculator`.
To remove it, delete the `.exe` and that folder. Full-screen exam or game windows can still cover it.

## Build it yourself

### Windows
You can verify source code and build exe file yourself under 10 mins.
With Python 3.9 or newer:

    pip install ziglang
    build.bat

Both versions appear in `bin\`.

### Mac
Install Apple’s command line tools, then run this in the source folder:

    xcode-select --install
    sh mac/build.sh

Both apps and their zips appear in `bin/`.

| Path | Contents |
|---|---|
| `src/` | calculation engine and maths routines |
| `src/ui/` | window, drawing and input (Windows) and the shared controls |
| `mac/` | Mac window, icon, build script and tests |
| `docs/` | screenshots used on this page |

## Accuracy
Results were compared with a public copy of the original page's script: 3,879 recorded key sequences
and 142 edge cases give the same displays.

## Credits
Original calculator by **TCS iON**. App icon by **Icon Place (Flaticon)**. Maths routines by the
**LLVM Project**. Full list: [CREDITS.md](CREDITS.md).

## Contributions

Contributions are welcome, including bug reports, feature ideas and pull requests, so fork this repository (forks are welcome!).
