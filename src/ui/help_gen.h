// Generated data. Do not edit by hand.
#pragma once
struct HelpLine { const wchar_t* text; float x, y, w, h, size; bool bold, underline; unsigned color; };
struct Bullet { float x, y; };
constexpr float HELP_VIEW_W = 435.00f, HELP_VIEW_H = 263.00f, HELP_TEXT_H = 763.00f;
constexpr HelpLine HELP_LINES[] = {
 {L"Calculator Instructions", 134.70f, 25.20f, 165.58f, 17.00f, 15.21f, true, false, 0x000000},
 {L"Allows you to perform basic and complex mathematical operations such", 10.00f, 57.41f, 412.59f, 15.00f, 13.00f, false, false, 0x000000},
 {L"as modulus, square root, cube root, trigonometric, exponential,", 10.00f, 72.41f, 360.59f, 15.00f, 13.00f, false, false, 0x000000},
 {L"logarithmic, hyperbolic functions, etc.", 10.00f, 87.41f, 213.16f, 15.00f, 13.00f, false, false, 0x000000},
 {L"You can operate the calculator using the buttons provided on screen", 10.00f, 102.41f, 391.97f, 15.00f, 13.00f, false, false, 0x000000},
 {L"with your mouse.", 10.00f, 117.41f, 98.27f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Do's:", 10.00f, 162.61f, 37.41f, 17.00f, 15.21f, true, true, 0x008000},
 {L"Be sure to press [C] when beginning a new calculation.", 50.00f, 194.81f, 316.53f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Simply an equation using parenthesis and other mathematical", 50.00f, 209.81f, 355.55f, 15.00f, 13.00f, false, false, 0x000000},
 {L"operators.", 50.00f, 224.81f, 58.55f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Use the predefined operations such as p (Pi), log, Exp to save", 50.00f, 239.81f, 356.98f, 15.00f, 13.00f, false, false, 0x000000},
 {L"time during calculation.", 50.00f, 254.81f, 132.97f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Use memory function for calculating cumulative totals.", 50.00f, 269.81f, 310.69f, 15.00f, 13.00f, false, false, 0x000000},
 {L"[M+]: Will add displayed value to memory.", 50.00f, 284.81f, 257.89f, 15.00f, 13.00f, true, false, 0x000000},
 {L"[MR]: Will recall the value stored in memory.", 50.00f, 299.81f, 272.70f, 15.00f, 13.00f, true, false, 0x000000},
 {L"[M-]: Subtracts the displayed value from memory.", 50.00f, 314.81f, 304.61f, 15.00f, 13.00f, true, false, 0x000000},
 {L"Be sure select the angle unit (Deg or Rad) before beginning any", 50.00f, 329.81f, 367.84f, 15.00f, 13.00f, false, false, 0x000000},
 {L"calculation.", 50.00f, 344.81f, 65.05f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Note: By default angle unit is set as Degree", 50.00f, 359.81f, 267.30f, 15.00f, 13.00f, true, false, 0x000000},
 {L"Dont's:", 10.00f, 390.02f, 51.75f, 17.00f, 15.21f, true, true, 0xff0000},
 {L"Perform multiple operations together.", 50.00f, 422.22f, 213.17f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Leave parenthesis unbalanced.", 50.00f, 437.22f, 180.70f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Change the angle unit (Deg or Rad) while performing a", 50.00f, 452.22f, 315.80f, 15.00f, 13.00f, false, false, 0x000000},
 {L"calculation..", 50.00f, 467.22f, 68.66f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Limitations:", 10.00f, 497.42f, 86.16f, 17.00f, 15.21f, true, true, 0x000000},
 {L"Keyboard operation is disabled.", 50.00f, 529.62f, 182.12f, 15.00f, 13.00f, false, false, 0x000000},
 {L"The output for a Factorial calculation is precise up to 14 digits.", 50.00f, 544.62f, 356.97f, 15.00f, 13.00f, false, false, 0x000000},
 {L"The output for Logarithmic and Hyperbolic calculations is precise", 50.00f, 559.62f, 372.14f, 15.00f, 13.00f, false, false, 0x000000},
 {L"up to 5 digits.", 50.00f, 574.62f, 77.33f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Modulus (mod) operation performed on decimal numbers with 15", 50.00f, 589.62f, 372.86f, 15.00f, 13.00f, false, false, 0x000000},
 {L"digits would not be precise.", 50.00f, 604.62f, 156.81f, 15.00f, 13.00f, false, false, 0x000000},
 {L"Use mod operation only if the number comprises of less", 50.00f, 634.62f, 347.47f, 15.00f, 13.00f, true, false, 0x000000},
 {L"than 15 digits i.e. mod operation provides best results for", 50.00f, 649.62f, 354.69f, 15.00f, 13.00f, true, false, 0x000000},
 {L"smaller numbers.", 50.00f, 664.62f, 107.66f, 15.00f, 13.00f, true, false, 0x000000},
 {L"The range of value supported by the calculator is 10(-323) to", 50.00f, 679.62f, 348.33f, 15.00f, 13.00f, false, false, 0x000000},
 {L"10(308).", 50.00f, 694.62f, 48.42f, 15.00f, 13.00f, false, false, 0x000000},
};
constexpr Bullet HELP_BULLETS[] = {{36.00f,202.31f},{36.00f,217.31f},{36.00f,247.31f},{36.00f,277.31f},{36.00f,337.31f},{36.00f,429.72f},{36.00f,444.72f},{36.00f,459.72f},{36.00f,537.12f},{36.00f,552.12f},{36.00f,567.12f},{36.00f,597.12f},{36.00f,687.12f}};
