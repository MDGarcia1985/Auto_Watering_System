# Naming Standards

This document defines the canonical naming conventions for files, folders, and assets in this repository.

Goals:
- Predictability
- Sortability
- Searchability
- Zero ambiguity at scale
- Low cognitive load for contributors

When in doubt: **clarity beats brevity**.

---

## General Rules

- Use **PascalCase** for file names unless otherwise specified
- Words are separated by underscores (`_`) when grouping is required
- Avoid abbreviations unless they are:
  - Industry-standard (UI, API, SVG, PCB)
  - Defined elsewhere in the codebase
- No spaces
- No version numbers in filenames (handled by git)
- No author names in filenames

---

## File Name Structure

Most files should follow this pattern:

```

<Category>*<Subcategory>*<Descriptor>_<Variant>.<ext>

```

Not all segments are required, but **order is fixed**.

---

## Categories (Required)

The first segment defines the file’s primary role.

Common categories:

- `Canvas`
- `Cell`
- `Port`
- `Signal`
- `Graph`
- `Node`
- `UI`
- `Icon`
- `Theme`
- `Grid`
- `Wire`
- `Simulation`
- `Editor`

**Examples**
```

Cell_Resistor.ts
Canvas_Controller.ts
Signal_Voltage.ts

```

---

## Subcategories (Optional)

Used when a category contains multiple conceptual layers.

Examples:
- `Graphics`
- `Logic`
- `State`
- `Controller`
- `Config`
- `Utils`

**Examples**
```

Cell_Graphics_Resistor.svg
Cell_Logic_Resistor.ts
Canvas_Controller_PanZoom.ts

```

---

## Descriptors (Recommended)

Describes *what the thing is*, not how it works.

Examples:
- `Blank`
- `Power`
- `Resistor`
- `Diode`
- `Minus`
- `Plus`
- `Ground`

**Examples**
```

Cell_Blank.ts
Cell_Graphics_Power.svg
Icon_Diode.svg

```

---

## Variants (Optional, but Ordered)

Variants are used for:
- Color
- Orientation
- State
- Theme

**Variant order (when multiple are used):**
1. Function / Symbol
2. Color
3. Orientation
4. State

**Examples**
```

Cell_Graphics_Minus_Blue.svg
Cell_Graphics_Diode_Black_Forward.svg
Icon_Power_Red.svg

```

---

## Color Naming

- Use plain language color names
- Avoid hex codes in filenames
- Match theme definitions exactly

Allowed examples:
- `Red`
- `Blue`
- `Green`
- `Yellow`
- `White`
- `Black`
- `Gray`

**Good**
```

Cell_Graphics_Plus_Red.svg

```

**Bad**
```

Cell_Graphics_Plus_#FF0000.svg

```

---

## Orientation & State Naming

Orientation:
- `Left`
- `Right`
- `Up`
- `Down`
- `Horizontal`
- `Vertical`

State:
- `Active`
- `Inactive`
- `Selected`
- `Disabled`
- `Error`

**Examples**
```

Cell_Graphics_Diode_Black_Right.svg
Cell_Graphics_Power_Green_Active.svg

```

---

## SVG & Graphic Assets

SVGs should always start with their logical owner.

**Correct**
```

Cell_Graphics_Minus_Blue.svg
Cell_Graphics_Resistor_Default.svg
Icon_Zoom_In.svg

```

**Incorrect**
```

minusBlue.svg
resistor_cell.svg
zoomIcon1.svg

```

SVG filenames must describe **what they represent**, not where they are used.

---

## TypeScript / Code Files

- One primary export per file
- Filename matches exported symbol exactly

**Example**
```

CellPower.ts  → export class CellPower
CellResistor.ts → export class CellResistor

```

For grouped logic:
```

Cell_Resistor_Logic.ts
Cell_Resistor_Config.ts

```

---

## Folder Naming

- Folders use **PascalCase**
- Plural only when holding collections

**Examples**
```

Cells/
Cells/Graphics/
Signals/
Ports/

```

---

## Anti-Patterns (Avoid These)

❌ Ambiguous names  
```

Thing.ts
Utils2.ts
NewCell.svg

```

❌ Over-compressed names  
```

CellRst.svg
PwSrc.ts

```

❌ Location-encoded names  
```

LeftPanelResistor.svg
TopBarIcon.svg

```

---

## Final Rule

If someone unfamiliar with the project cannot guess what a file is **without opening it**, rename it.

Naming is part of the architecture.
```


---

## Code Symbol Casing

- Use `PascalCase` for classes and structs.
- Use `camelCase` for functions and local variables.
- Use a trailing underscore for private member variables.
- Use `UPPER_SNAKE_CASE` for fixed pin assignments and compile-time constants in sketch wiring code.

## File Name and Class Alignment

- Match the file name to the primary class it contains.
- Keep header and source names aligned: `ValveActuator.h` pairs with `ValveActuator.cpp`.

## Embedded and Arduino-Specific Rules

- Prefer names that reflect hardware purpose rather than raw component type.
- Use explicit names for timing values: `bootDelayMs`, `cooldownMs`.
- Name booleans so they read clearly in conditions: `activeLow`, `dryWhenGreaterOrEqual`.
