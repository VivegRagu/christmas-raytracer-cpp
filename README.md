# christmas-raytracer-cpp
🎄 C++ Christmas Ray Tracer - A festive scene with decorated tree, ornaments, lights, and holiday cheer rendered with ray tracing algorithms!
# 🎄 Christmas Ray Tracer - C++

## 🎅 Project Overview
A festive C++ ray tracing project creating a complete Christmas scene with a decorated tree, ornaments, lights, and holiday elements. This creative application demonstrates advanced graphics programming through a seasonal theme with realistic material effects and lighting.

## ✨ Festive Features
- **Decorated Christmas Tree**: Realistic pine tree with ornaments and lights
- **Holiday Lighting**: Twinkling Christmas lights with glow effects
- **Ornaments & Decorations**: Reflective balls, tinsel, and star topper
- **Snow Environment**: Snow-covered ground with realistic scattering
- **Gift Boxes**: Colorful presents under the tree with wrapping effects
- **Fireplace Glow**: Warm ambient lighting from fireplace simulation

## 🎨 Scene Elements
1. **Christmas Tree** (cone geometry with texture mapping)
2. **Ornaments** (spheres with metallic/glossy materials)
3. **String Lights** (small emissive spheres along branches)
4. **Snow** (particle system or displacement mapping)
5. **Gifts** (cubes with patterned textures)
6. **Star Topper** (emissive material with glow)
7. **Fireplace** (area light source with flicker effect)

## 🏗️ Technical Implementation

### Core Components:
```cpp
class ChristmasScene : public Scene {
public:
    void build() override {
        // Tree construction
        addObject(ChristmasTree(Vec3(0,0,0), height=3.0));
        
        // Add ornaments
        for(int i = 0; i < 50; i++) {
            addObject(Ornament(randomPositionOnTree(), 
                               randomColor(), 
                               MaterialType::GLOSSY));
        }
        
        // Add lights
        addLight(ChristmasLight(stringPosition, Color::WARM_WHITE, 2.0));
        
        // Snow layer
        addObject(SnowPlane(y=-0.5, roughness=0.8));
    }
};
