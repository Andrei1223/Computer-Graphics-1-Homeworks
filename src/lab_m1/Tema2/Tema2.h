#pragma once

#include <ft2build.h>
#include FT_FREETYPE_H

#include "components/simple_scene.h"
#include "lab_m1/Tema2/3D_Camera.h"

#include "lab_m1/Tema2/Constants2.h"
#include "lab_m1/Tema2/Terrain.h"
#include "lab_m1/Tema2/Drone.h"
#include "lab_m1/Tema2/Gate.h"
#include"lab_m1/Tema2/Minimap.h"
#include"lab_m1/Tema2/Frame.h"

#include "utils/glm_utils.h"


namespace m1
{
    class Tema2 : public gfxc::SimpleScene
    {
     public:
        Tema2();
        ~Tema2();

        void Init() override;

     private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void RenderMesh(Mesh *mesh, Shader *shader, const glm::mat4 &modelMatrix) override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

     protected:
         struct Character {
            GLuint TextureID;  // ID of the glyph texture
            glm::ivec2 Size;   // Size of glyph
            glm::ivec2 Bearing; // Offset from baseline to top-left of glyph
            GLuint Advance;    // Offset to advance to next glyph
         };

        Minimap *minimap;
        Drone *playerDrone;
        Terrain *terrain;
        glm::mat4 projectionMatrix, viewMatrix;
        std::map<GLchar, Character> Characters;

        // used to save the best run
        std::vector<Frame *> savedPath;
        std::vector<Frame *> currentPath;
        float bestTime = MAXFLOAT;
        float currentFrameTime = 0;
        float replayFrameIndex = 0;
        float replayFrameTime = 0, referenceTime = 0;

        bool renderMinimap = false, isTerrain = false;

        float oxDirection = 1, ozDirection = 1, oyDirection = 1;

        bool isRace;
        int numberOfGates;

        float spaceKeyPressed = Engine::GetElapsedTime();

        void render_text_setup();

        void startRun();
        void finishRun();
        void saveFrame(float deltaSeconds);
        void replayRun(float deltaSeconds);

        void updateRaceStats(float deltaTimeSeconds);

        void updateDronePosition(float deltaTimeSeconds);

        float fov = RADIANS(60), aspect = window->props.aspectRatio, p_zNear = 0.01f, p_zFar = 200.0f;

        void RenderText(std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color);

        void RenderComplexMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::vec3& color, bool is_shadow = false);

        void updateTerrain(float deltaTimeSeconds);

        void updatePlayer(float deltaTimeSeconds);

        void updateDrone(Drone * drone, float deltaTimeSeconds);

        void addArrow();
    };
}   // namespace m1
