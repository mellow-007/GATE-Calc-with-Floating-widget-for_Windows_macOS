# GATE Calculator with Floating Widget

**Floating GATE Calculator** is an virtual scientific calculator for GATE practice, built as
a native app for Windows and macOS. It works offline, with nothing to install.

Keep it above your notes, PDFs or mock tests with **Always on top**, or minimise it into a small
**floating widget** that you can drag anywhere. Your current calculation is still there when you bring it back.
You can also make the calculator and the widget see-through with separate **opacity sliders**.

It is modelled on the TCS iON on-screen calculator, with trigonometric, inverse and hyperbolic functions,
logarithms, powers, roots, factorial, modulus and memory keys, in Deg or Rad. Input is by mouse only, to
build the habit of using an on-screen calculator.

### [⬇ Download GATE-Calculator.exe](https://github.com/mellow-007/GATE-calculator-with-Floating-widget_.EXE/raw/main/GATE-Calculator.exe)
### [⬇ Download for Mac](https://github.com/mellow-007/GATE-calculator-with-Floating-widget_.EXE/raw/main/GATE-Calculator-mac.zip)

> **Notice for Mac users:** the Mac version is new and has not been fully tested.
>
> **Tested automatically:** it builds for Apple silicon and Intel, and the calculation and control logic tests pass on both.
> On Apple silicon it also launches and draws the calculator window.
>
> **Not tested by hand on a real Mac:** clicking, dragging, the floating widget, Help scrolling, opacity, Always on top,
> saved settings, the first-launch security prompt, launching on Intel and older macOS versions.
>
> **Known limits:** the window position is not saved, Cmd+Q is not set up (use **X**), and it may not stay over full-screen apps.

<p align="center"><img src="docs/calculator.png" alt="GATE Calculator" width="600"></p>

## Run it on Windows
1. Download `GATE-Calculator.exe` using the link at the top.
2. Double-click it. There is nothing to install.

For 64-bit Windows 10 or 11. The app is not code-signed, so SmartScreen may warn you the first time
(**More info**, then **Run anyway**). Do that only if you trust where you downloaded it from.

Use the mouse: the keyboard is disabled, as in the original. Press **C** before a new calculation.

## Run it on a Mac
1. Download `GATE-Calculator-mac.zip` using the link at the top and unzip it.
2. Open **GATE Calculator**. You can move it to Applications first.
3. The app is not notarised by Apple, so macOS may block it. If you trust where you downloaded it from, open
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
To remove it, delete `GATE-Calculator.exe` and that folder. Full-screen exam or game windows can still cover it.

## Security (Windows)
[![VirusTotal](https://img.shields.io/badge/VirusTotal-View%20report-394EFF?logo=virustotal)](https://www.virustotal.com/gui/file/e1c86fa98e9c574b13405add169f8846ad79d99c83dedd358e57e481de560b11)

SHA-256: `e1c86fa98e9c574b13405add169f8846ad79d99c83dedd358e57e481de560b11`

## Build it yourself

### Windows
You can verify source code and build exe file yourself under 10 mins.
With Python 3.9 or newer:

    pip install ziglang
    build.bat

The program appears in `bin\`.

### Mac
Install Apple’s command line tools, then run this in the source folder:

    xcode-select --install
    sh mac/build.sh

The app and its zip appear in `bin/`.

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
