#pragma once

#include <string>
#include <unordered_map>

#include "components/simple_scene.h"
#include "components/transform.h"

#include "lab_m1/Tema3/Ballon.h"
#include "lab_m1/Tema3/Plain.h"


namespace m1
{
    class Tema3 : public gfxc::SimpleScene
    {
     public:
        Tema3();
        ~Tema3();

        void Init() override;

     private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void DrawBallon(Ballon *b);

        void RenderSimpleMesh(Mesh *mesh, Shader *shader, const glm::mat4 &modelMatrix, Texture2D *texture1 = NULL);

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        void generateBallons();
        float generateRandom(float min, float max);

        Plain *plain;

        std::vector<Texture2D *> ballonTextures;

        std::unordered_map<std::string, Texture2D *> mapTextures;
        int numberBallons = 5;

        // each ballon has its own light
        std::vector<glm::vec3> lightPosition;
        std::vector<glm::vec3> lightColor;
        unsigned int materialShininess;
        float materialKd;
        float materialKs;

        int deformate = 0, isTerrain = 0, isSun = 0;
        std::vector<Ballon *> ballons;
    };
}   // namespace m1
