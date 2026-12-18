# Project Corrode 
Corrode 

## Simulation color guide

The simulation starts in the **vegetation view**. Use the **left and right arrow keys** to cycle through terrain views. Watch for a cyan flash, then follow the patch of ground the cube leaves behind as it regrows.

### Creatures

| Cube color | RGB (0–1) | Meaning |
| --- | --- | --- |
| Red | `1.0, 0.1, 0.1` | Alive and at or below its hunger threshold |
| Amber | `1.0, 0.55, 0.0` | Above its hunger threshold |
| Cyan | `0.0, 1.0, 1.0` | Ate vegetation within the last 0.35 seconds |
| Gray | `0.25, 0.25, 0.25` | Dead and stationary |

Each successful bite restarts the cyan flash, even if the creature is still hungry. Death overrides the flash.

### Vegetation

Cover is the percentage of a cell's local vegetation capacity currently available. Colors blend between the values below. Lighting and shadows affect how the colors appear on screen.

| Terrain color | RGB (0–255) | Cover | Meaning |
| --- | --- | ---: | --- |
| Brown | `95, 22, 5` | 0% | Bare soil |
| Gold | `245, 146, 24` | 35% | Sparse vegetation |
| Light green | `45, 158, 18` | 65% | Growing vegetation, the starting level on fertile land |
| Deep green | `5, 78, 25` | 100% | Fully regrown for this cell |
| Blue | `12, 80, 195` | — | Water, where vegetation cannot grow |

## To-Do (current, will be refreshed once these items are completed)
* Camera
* Lighting/Shading
* Skybox
* Model Loading
  * use assimp probabbly 