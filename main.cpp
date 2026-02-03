#include <iostream>
#include <fstream>
#include <ranges>

#include "Camera.hpp"
#include "Ray.hpp"
#include "Scene.hpp"
#include "Sphere.hpp"
#include "Vector3.hpp"
#include "Screen.hpp"
#include "YourRayTracer.hpp"
#include <chrono>
#include <ctime>
#include <random>


// Random material generator function
Material getRandomMaterial(const std::vector<Material>& materials) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, materials.size() - 1);
    return materials[dis(gen)];
}

int main() {
    const unsigned int width = 2560;
    const unsigned int height = 1600 ;
    Screen screen(width, height);
    Camera camera;
    camera.setEyePoint(vec3(0.0,1.0,-5.0));
    camera.setLookAt(vec3(0.0,0.0,0.0));

    Scene scene(vec3(0.0,0.0,0.0));

    Material black = Material(vec3(0.1, 0.1, 0.1), vec3(0.3, 0.3, 0.3), vec3(1, 1, 1), 8, 0.3);
    Material glass = Material(vec3(0.3, 0.3, 0.3), vec3(0.5, 0.5, 0.5), vec3(1, 1, 1), 8, 0.2, 1.52);
    Material mirror = Material(vec3(1.0, 1.0, 1.0), vec3(1,1,1), vec3(1, 1, 1), 8, 0.1);
    Material red = Material(vec3(1, 0, 0), vec3(1, 0, 0), vec3(1, 1, 1), 8, 0.8);
    Material cyan = Material(vec3(0, 1, 1), vec3(0, 1, 1), vec3(1, 1, 1), 8, 0.8);
    Material yellow = Material(vec3(1, 1, 0), vec3(1, 1, 0), vec3(1, 1, 1), 8, 0.8);
    Material gold = Material(vec3(1, 1, 0), vec3(1,1,0), vec3(1, 1, 1), 8, 0.5;
    Material green = Material(vec3(0, 0.25, 0), vec3(0, 0.25, 0), vec3(1, 1, 1), 8, 0.9);
    Material green1 = Material(vec3(0, 0.3, 0), vec3(0, 0.3, 0), vec3(1, 1, 1), 8, 0.9);
    Material green2 = Material(vec3(0, 0.35, 0), vec3(0, 0.35, 0), vec3(1, 1, 1), 8, 0.9);
    Material green3 = Material(vec3(0, 0.4, 0), vec3(0, 0.4, 0), vec3(1, 1, 1), 8, 0.9);
    Material green4 = Material(vec3(0, 0.45, 0), vec3(0, 0.45, 0), vec3(1, 1, 1), 8, 0.9);
    Material white = Material(vec3(0.3, 0.3, 0.3), vec3(0.5, 0.5, 0.5), vec3(1, 1, 1), 8, 0.8);

        // Store materials in a vector
        std::vector<Material> materials = {green,green1,green2,green3,green4};

        const int numPoints = 30;
        const float radiusIncrement = 1.0f / 24.0f; // 0 to 1 with 1/6 increment
        const float baseRadius = 1.0f;

        for (float i = -12; i < 12; ++i) {
            float currentRadius = baseRadius - (i+12) * radiusIncrement;
            float y = 2.5 * i / 12;
            printf("height = %f\n", y);
            printf("radius = %f\n", currentRadius);
            for (int j = 0; j < numPoints; ++j) {
                float angle = 2 * M_PI * j / numPoints;
                float x = currentRadius * cos(angle);
                float z = currentRadius * sin(angle);
                Material randomMaterial = getRandomMaterial(materials);
                Sphere ball = Sphere(0.25, vec3{x,y,z},  randomMaterial);
                Sphere spheres[1] = {ball};
                for(auto sphere: spheres) {
                    scene.addSphere(sphere);
                }
            }
        }

        Sphere Ornament = Sphere(0.4, vec3{0,2.5,0},  gold);
        Sphere spheres[1] = {Ornament};
        for(auto sphere: spheres) {
            scene.addSphere(sphere);
        }

    YourRayTracer renderer(9);
    renderer.setCamera(camera);
    renderer.setScene(scene);
    auto start = std::chrono::system_clock::now();
    // Some computation here
    renderer.render(screen);
    auto end = std::chrono::system_clock::now();

    std::chrono::duration<double> elapsed_seconds = end-start;
    std::time_t end_time = std::chrono::system_clock::to_time_t(end);

    std::cout << "elapsed time: " << elapsed_seconds.count() << "s"
              << std::endl;

    screen.saveAsPNG("image.png");
    return 0;
}
