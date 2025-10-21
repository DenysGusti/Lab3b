# Claim

In this lab, I have implemented the following tasks:

## T1: (10%) Parse and raycast triangles (meshes read from obj files) (example4.xml).

## T2: (10%) Implement basic reflection (perfect specular - example5.xml)

## T3: (10%) Implement basic refraction (perfect specular - example6.xml)

## T4: (10%) Add basic (color image) texture mapping for triangles. This requires the functionality to read .png files (example6.xml)

## T5: (10%) Add camera transformations (example7.xml)

## T6: (10%) Add texture mapping for spheres (example8.xml)

## T7: (20%) Add object transformations (translation, scaling, rotation) (example9.xml)

## EF5: (10%) Depth of field & real camera lense. (Effect name: dof)

## EF7: (10%) Proper reflection/refraction (based on Fresnel's + Beer's law) (Effect name: fresnel)

## EF8: (5%) Spot light sources. (Effect name: spot)

## B6: implement antialiasing using supersampling

---

## Tested Environments

### Development Computer:

- **OS:** Windows 11 24H2

### Testing Computer:

- ALMIGHTY
- **OS:**  Linux almighty 5.15.0-131-generic #141-Ubuntu SMP Fri Jan 10 21:18:28 UTC 2025 x86_64 x86_64 x86_64 GNU/Linux

---

## Additional And General Remarks:

---

## Resources:

- [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)
- [Chess Figure Prototypes](https://youtu.be/Qz0KTGYJtUk?si=mxlcFUs-WUHoAEkJ)
- [Fresnel's law](https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-shading/reflection-refraction-fresnel.html)
- [Beer's law](https://blog.demofox.org/2017/01/09/raytracing-reflection-refraction-fresnel-total-internal-reflection-and-beers-law/)

---

## How to Run

1. **Change into the project base directory.**

Before running any commands, make sure you are in the project root (where `project.sh` is located).

2. **Make the build script executable.**

```bash
chmod +x project.sh
```

3. **Configure the project.**

```bash
./project.sh configure --release
```

4. **Build the project.**

```bash
./project.sh build --release
```

5. **Run the executable.**

   Options like ```-dof```, ```-fresnel``` etc. trigger feature activation and implicitly expect config
   in ```<option>.xml```.

```bash
./project.sh run --release <path-to-scene.xml> [-dof] [-fresnel] ...
```

Make sure the scene XML file path is correct relative to the current working directory.

### Examples:

```bash
./project.sh run --release ../scenes/example1.xml
```

```bash
./project.sh run --release ../scenes/example2.xml
```

```bash
./project.sh run --release ../scenes/example3.xml
```

```bash
./project.sh run --release ../scenes/example4.xml
```

```bash
./project.sh run --release ../scenes/example5.xml
```

```bash
./project.sh run --release ../scenes/example6.xml
```

```bash
./project.sh run --release ../scenes/example7.xml
```

```bash
./project.sh run --release ../scenes/example8.xml
```

```bash
./project.sh run --release ../scenes/example9.xml
```

```bash
./project.sh run --release ../scenes/chess.xml -dof
```

```bash
./project.sh run --release ../scenes/example6.xml -fresnel
```

```bash
./project.sh run --release ../scenes/example7.xml -fresnel
```

```bash
./project.sh run --release ../scenes/chess.xml -supersampling
```

6. **Clean build files if needed.**

```bash
./project.sh clean
```

---