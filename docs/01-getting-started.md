# 1. Getting started

[Contents](README.md) · Next: [Points and vectors](02-points-and-vectors.md)

## Three projects, one solution

`Computational Geometry.sln` contains three projects:

| Project | Builds | Purpose |
|---|---|---|
| `geometry` | a static library | All the mathematics. It knows nothing about windows or drawing. |
| `tests` | a console program | Checks the library. |
| `viewer` | a window program | Shows the algorithms on eight pages, with SFML 2.5.1. |

![Layers of the project](images/01-project-structure.png)

The library itself is built in layers. Read them from the bottom up:

- **core**: the basic objects, such as a point or a plane.
- **operations**: questions about those objects, such as "are they parallel?"
- **polygon**: shapes made of many points, and algorithms on them.
- **hull**: convex hulls in 2D and 3D.
- **spatial**: trees that find points quickly.
- **graph**: vertices and edges. It does not use the other folders at all.

There is one exception to the tidy picture: `core/Plane.cpp` uses `Collinear` from `operations/Orientation.h`, because three points on one line cannot define a plane.

Everything in the library lives in the namespace `Tensor`. Some operations have a namespace of their own inside it, so a call reads like a sentence: `Distance::PointToPlane(p, plane)`.

## Build and run

You need Visual Studio 2022 with the "Desktop development with C++" workload. The projects use C++17 and are set up for **x64** only.

1. Open `Computational Geometry.sln`.
2. Choose `Debug` and `x64` in the toolbar.
3. Press `Ctrl+Shift+B` to build.
4. Right-click a project, choose **Set as Startup Project**, and press `Ctrl+F5`.

Start with `tests`. The last line should be:

```text
65 of 65 tests passed
```

Then start `viewer`. SFML is already in the repository. A build step copies its DLLs and the font next to the program.

### Without Visual Studio

The library and the tests are plain C++17. From the root folder, with g++ in a Linux or Git Bash shell:

```bash
g++ -std=c++17 -I. geometry/*/*.cpp tests/*.cpp -o run_tests
./run_tests
```

`-I.` matters: every include starts at the root folder, for example `#include "geometry/core/Point.h"`.

## Your first program

```cpp
#include "geometry/core/Point.h"
#include "geometry/operations/Distance.h"
#include <iostream>

int main() {
    const Tensor::Point a(1, 1);
    const Tensor::Point b(4, 5);
    std::cout << a << " to " << b << " is "
              << Tensor::Distance::PointToPoint(a, b) << '\n';
}
```

```text
Point(1, 1, 0) to Point(4, 5, 0) is 5
```

All coordinates are 3D. If you leave out Z it is 0, so 2D points need no extra type.

## If something goes wrong

| Problem | Likely cause |
|---|---|
| `Could not load arial.ttf` | The program was started from a folder without the font. Start it from Visual Studio, or from the folder that contains the `.exe`. |
| A missing `sfml-...dll` | The DLLs are not next to the `.exe`. Rebuild `viewer`. |
| `cannot open include file 'geometry/...'` | The root folder is not in the include directories. |
| Linker errors about `Tensor::...` | The program does not link against `geometry`. Add a project reference. |

[Contents](README.md) · Next: [Points and vectors](02-points-and-vectors.md)
