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
<td width="50%" valign="top"><img src="docs/arithmetic.png" alt="Brackets and arithmetic"><br><b>Brackets and arithmetic</b><br><kbd>(</kbd> <kbd>2</kbd> <kbd>+</kbd> <kbd>3</kbd> <kbd>)</kbd> <kbd>*</kbd> <kbd>4</kbd> <kbd>=</kbd> gives 20</td>
<td width="50%" valign="top"><img src="docs/trigonometry.png" alt="Trigonometry in degrees"><br><b>Trigonometry in degrees</b><br><kbd>3</kbd> <kbd>0</kbd> <kbd>sin</kbd> gives 0.5</td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/radians.png" alt="Trigonometry in radians"><br><b>Trigonometry in radians</b><br>Select Rad, then <kbd>π</kbd> <kbd>/</kbd> <kbd>2</kbd> <kbd>=</kbd> <kbd>sin</kbd> gives 1</td>
<td width="50%" valign="top"><img src="docs/inverse-trig.png" alt="Inverse trigonometry"><br><b>Inverse trigonometry</b><br><kbd>.</kbd> <kbd>5</kbd> <kbd>sin⁻¹</kbd> gives 30</td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/hyperbolic.png" alt="Hyperbolic functions"><br><b>Hyperbolic functions</b><br><kbd>1</kbd> <kbd>sinh</kbd>. Also cosh, tanh and their inverses</td>
<td width="50%" valign="top"><img src="docs/logarithms.png" alt="Logarithms"><br><b>Logarithms</b><br><kbd>1</kbd> <kbd>0</kbd> <kbd>0</kbd> <kbd>0</kbd> <kbd>log</kbd> gives 3. Also ln, log₂x, log<sub>y</sub>x</td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/powers.png" alt="Powers"><br><b>Powers</b><br><kbd>2</kbd> <kbd>xʸ</kbd> <kbd>1</kbd> <kbd>0</kbd> <kbd>=</kbd> gives 1024. Also x², x³, eˣ, 10ˣ</td>
<td width="50%" valign="top"><img src="docs/roots.png" alt="Roots"><br><b>Roots</b><br><kbd>1</kbd> <kbd>4</kbd> <kbd>4</kbd> <kbd>√</kbd> gives 12. Also cube root and y-th root</td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/factorial.png" alt="Factorial"><br><b>Factorial</b><br><kbd>5</kbd> <kbd>n!</kbd> gives 120</td>
<td width="50%" valign="top"><img src="docs/modulus.png" alt="Modulus"><br><b>Modulus</b><br><kbd>1</kbd> <kbd>7</kbd> <kbd>mod</kbd> <kbd>5</kbd> <kbd>=</kbd> gives 2</td>
</tr>
<tr>
<td width="50%" valign="top"><img src="docs/exponent.png" alt="Scientific notation"><br><b>Scientific notation</b><br><kbd>2</kbd> <kbd>Exp</kbd> <kbd>3</kbd> <kbd>=</kbd> gives 2000</td>
<td width="50%" valign="top"><img src="docs/memory.png" alt="Memory"><br><b>Memory</b><br><kbd>2</kbd> <kbd>5</kbd> <kbd>MS</kbd> stores 25 and shows <b>M</b>. <kbd>MR</kbd> recalls, <kbd>M+</kbd> adds, <kbd>M-</kbd> subtracts, <kbd>MC</kbd> clears</td>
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
<td width="50%" valign="top"><img src="docs/help-do.png" alt="Do's"><br><b>Do's</b><br>Scroll with the mouse wheel or the scroll bar</td>
<td width="50%" valign="top"><img src="docs/help-limits.png" alt="Don'ts and limitations"><br><b>Don'ts and limitations</b><br>Precision limits and keyboard note</td>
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
and 142 edge cases give the same displays. The live TCS page may differ from that copy.

## Credits
Original calculator by **TCS iON**. App icon by **Icon Place (Flaticon)**. Maths routines by the
**LLVM Project**. Full list: [CREDITS.md](CREDITS.md).
