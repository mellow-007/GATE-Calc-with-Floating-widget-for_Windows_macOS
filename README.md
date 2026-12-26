# GATE Calculator with Floating Widget

**Floating GATE Calculator** is an unofficial virtual scientific calculator for GATE practice, built as
a native Windows app. It works offline from a single `.exe`, with nothing to install.

Keep it above your notes, PDFs or mock tests with **Always on top**, or minimise it into a small
**floating widget** that you can drag anywhere. Your current calculation is still there when you bring it back.

It is modelled on the TCS iON on-screen calculator, with trigonometric, inverse and hyperbolic functions,
logarithms, powers, roots, factorial, modulus and memory keys, in Deg or Rad. Input is by mouse only, to
build the habit of using an on-screen calculator.

### [⬇ Download GATE-Calculator.exe](https://github.com/mellow-007/GATE-calculator-with-Floating-widget_.EXE/raw/main/GATE-Calculator.exe)

> **Unofficial.** Not made or endorsed by the GATE organisers or TCS. See [CREDITS.md](CREDITS.md).

<p align="center"><img src="docs/calculator.png" alt="GATE Calculator" width="600"></p>

## Run it
1. Download `GATE-Calculator.exe` using the link at the top.
2. Double-click it. There is nothing to install.

For 64-bit Windows 10 or 11. The app is not code-signed, so SmartScreen may warn you the first time
(**More info**, then **Run anyway**). Do that only if you trust where you downloaded it from.

Use the mouse: the keyboard is disabled, as in the original. Press **C** before a new calculation.

## Calculations
<table>
<tr>
<td width="50%" valign="top"><img src="docs/arithmetic.png" alt="Brackets and arithmetic"></td>
<td width="50%" valign="top"><img src="docs/trigonometry.png" alt="Trigonometry in degrees"></td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/radians.png" alt="Trigonometry in radians"></td>
<td width="50%" valign="top"><img src="docs/inverse-trig.png" alt="Inverse trigonometry"></td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/hyperbolic.png" alt="Hyperbolic functions"></td>
<td width="50%" valign="top"><img src="docs/logarithms.png" alt="Logarithms"></td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/powers.png" alt="Powers"></td>
<td width="50%" valign="top"><img src="docs/roots.png" alt="Roots"></td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/factorial.png" alt="Factorial"></td>
<td width="50%" valign="top"><img src="docs/modulus.png" alt="Modulus"></td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/exponent.png" alt="Scientific notation"></td>
<td width="50%" valign="top"><img src="docs/memory.png" alt="Memory"></td>
</tr>
</table>

Other keys: <kbd>⟵</kbd> deletes a digit, <kbd>C</kbd> clears, <kbd>+/-</kbd> changes sign, <kbd>1/x</kbd>, <kbd>|x|</kbd>, <kbd>%</kbd>, <kbd>e</kbd>.

## Floating widget
Press minimise and the calculator shrinks to a small bar you can drag anywhere. Press maximise to
bring it back with your calculation still there. **X** closes the app.

<img src="docs/floating-widget.png" alt="Floating widget" width="200">

## Help and settings
<table>
<tr>
<td width="50%" valign="top"><img src="docs/help.png" alt="Help"><br><b>Help</b><br>Press Help for the instructions, Back to return</td>
<td width="50%" valign="top"><img src="docs/always-on-top.png" alt="Always on top"><br><b>Always on top</b><br>The switch at the top of Help. Off by default; keeps the calculator above other windows</td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/help-do.png" alt="Do's"></td>
<td width="50%" valign="top"><img src="docs/help-limits.png" alt="Don'ts and limitations"></td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/help-end.png" alt="End of help"><br><b>End of help</b><br>Supported range and credits</td>
</tr>
</table>

The app remembers its position and the Always on top choice in `%APPDATA%\GATECalculator`.
To remove it, delete `GATE-Calculator.exe` and that folder. Full-screen exam or game windows can still cover it.

## Build it yourself
With Python 3.9 or newer:

    pip install ziglang
    build.bat

The program appears in `bin\`.

| Path | Contents |
|---|---|
| `src/` | calculation engine and maths routines |
| `src/ui/` | window, drawing and input |
| `docs/` | screenshots used on this page |

## Accuracy
Results were compared with a public copy of the original page's script: 3,879 recorded key sequences
and 142 edge cases give the same displays.

## Credits
Original calculator by **TCS iON**. App icon by **Icon Place (Flaticon)**. Maths routines by the
**LLVM Project**. Full list: [CREDITS.md](CREDITS.md).
