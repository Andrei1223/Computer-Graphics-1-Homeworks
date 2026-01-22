#include "lab_m1/Tema3/Tema3.h"

#include <vector>
#include <string>
#include <iostream>

using namespace std;
using namespace m1;


Tema3::Tema3()
{
}


Tema3::~Tema3()
{
    for (Ballon *b : ballons)
        delete b;
}

float Tema3::generateRandom(float min, float max)
{
    static bool initialized = false;
    if (!initialized) {
        std::srand(std::time(0));
        initialized = true;
    }

    float random = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
    return min + random * (max - min);
}

void Tema3::generateBallons()
{
    float velocity;

    // generate all the random ballons with random radius and velocity
    for (int i = 0; i < numberBallons; i++) {
        velocity = generateRandom(0.1f, 0.6f);

        auto center = glm::vec3(generateRandom(2, 7), generateRandom(3.5f, 10), generateRandom(2, 7));

        ballons.push_back(new Ballon(center, 
                                    generateRandom(1.5f, 20), // generate the trajectory radius 
                                    velocity,
                                    generateRandom(1, 20), // a different offset for each ballon
                                    ballonTextures[(int)generateRandom(0, ballonTextures.size())]));

        lightPosition.push_back(center);

        // generate a random color for the light
        while (1) {
            glm::vec3 color = glm::vec3(generateRandom(0, 1), generateRandom(0, 1), generateRandom(0, 1));

            // check if the color is too close to black
            if (color.x <= 0.1f && color.y <= 0.1f && color.z <= 0.1f)
                continue;

            lightColor.push_back(color);
            break;
        }
        
    }
}


void Tema3::Init()
{
    const string sourceTextureDir = PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema3", "textures"); 

    // load the textures
    Texture2D* texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "crate.jpg").c_str(), GL_REPEAT);
    mapTextures["crate"] = texture;

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "base_ground.jpg").c_str(), GL_REPEAT);
    mapTextures["ground_t1"] = texture;

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "top_ground.png").c_str(), GL_REPEAT);
    mapTextures["ground_t2"] = texture;

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "sun.png").c_str(), GL_REPEAT);
    mapTextures["sun"] = texture;


    // load the ballon textures
    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "lv.jpg").c_str(), GL_REPEAT);
    ballonTextures.push_back(texture);

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "gucci.jpg").c_str(), GL_REPEAT);
    ballonTextures.push_back(texture);

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "chanel.jpg").c_str(), GL_REPEAT);
    ballonTextures.push_back(texture);

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "dior.jpg").c_str(), GL_REPEAT);
    ballonTextures.push_back(texture);

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "goyard.jpg").c_str(), GL_REPEAT);
    ballonTextures.push_back(texture);

    texture = new Texture2D();
    texture->Load2D(PATH_JOIN(sourceTextureDir, "heightmap256.png").c_str(), GL_REPEAT);
    mapTextures["h_map"] = texture;

    plain = new Plain();

    // create the ballons
    generateBallons();

    // load meshes
    Mesh* mesh = new Mesh("box");
    mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
    meshes[mesh->GetMeshID()] = mesh;

    mesh = new Mesh("plain");
    mesh->InitFromData(plain->getVertices(), plain->getNormals(), plain->getTextCoords(), plain->getIndices());
    meshes[mesh->GetMeshID()] = mesh;   

    mesh = new Mesh("sphere");
    mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
    meshes[mesh->GetMeshID()] = mesh;

    // create a shader program for drawing face polygon with the color of the normal
    Shader *shader = new Shader("LabShader");
    shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema3", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
    shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema3", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
    shader->CreateAndLink();
    shaders[shader->GetName()] = shader;

    materialShininess = 5;
    materialKd = 21.0;
    materialKs = 10.5;
}


void Tema3::FrameStart()
{
    // clears the color buffer and depth buffer
    glClearColor(240.0 / 256.0, 151 / 256.0, 43 / 256.0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema3::Update(float deltaTimeSeconds)
{
    int i = 0;
    // move and draw all the ballons
    for (Ballon *b : ballons) {
        lightPosition[i++] = b->move(deltaTimeSeconds);
        DrawBallon(b);
    }

    // draw the plain
    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, glm::vec3(-plain->MAP_LENGTH / 2, 0, -plain->MAP_LENGTH / 2));
    isTerrain = 1;
    RenderSimpleMesh(meshes["plain"], shaders["LabShader"], modelMatrix, mapTextures["ground_t1"]);
    isTerrain = 0;

    // draw the sun
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, glm::vec3(25, 25, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(4.5f));
    isSun = 1;
    RenderSimpleMesh(meshes["sphere"], shaders["LabShader"], modelMatrix, mapTextures["sun"]);
    isSun = 0;
}

void Tema3::DrawBallon(Ballon *b)
{
    glm::vec3 pos = b->getSpherePosition();

    // draw the sphere
    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, pos);
    modelMatrix = glm::scale(modelMatrix, glm::vec3(2));
    deformate = 1;
    RenderSimpleMesh(meshes["sphere"], shaders["LabShader"], modelMatrix, b->getTexture());
    deformate = 0;
    
    // draw the base of the ballon
    pos = b->getBasePositioon();

    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, pos);
    modelMatrix = glm::scale(modelMatrix, glm::vec3(BASE_LEN_OX, BASE_HEIGHT, BASE_LEN_OZ));
    RenderSimpleMesh(meshes["box"], shaders["LabShader"], modelMatrix, mapTextures["crate"]);

    for (int i = 0; i < 4; i++) {
        pos = b->getSidePosition(i);

        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, pos);
        modelMatrix = glm::scale(modelMatrix, glm::vec3(SIDE_LEN_OX, SIDE_HEIGHT, SIDE_LEN_OZ));
        RenderSimpleMesh(meshes["box"], shaders["LabShader"], modelMatrix, mapTextures["crate"]);
    }
}


void Tema3::FrameEnd()
{
    //DrawCoordinateSystem();
}


void Tema3::RenderSimpleMesh(Mesh *mesh, Shader *shader, const glm::mat4 & modelMatrix, Texture2D* texture1)
{
    if (!mesh || !shader || !shader->GetProgramID())
        return;

    // render an object using the specified shader and the specified position
    glUseProgram(shader->program);

    // bind model matrix
    GLint loc_model_matrix = glGetUniformLocation(shader->program, "Model");
    glUniformMatrix4fv(loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // bind view matrix
    glm::mat4 viewMatrix = GetSceneCamera()->GetViewMatrix();
    int loc_view_matrix = glGetUniformLocation(shader->program, "View");
    glUniformMatrix4fv(loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // bind projection matrix
    glm::mat4 projectionMatrix = GetSceneCamera()->GetProjectionMatrix();
    int loc_projection_matrix = glGetUniformLocation(shader->program, "Projection");
    glUniformMatrix4fv(loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    float time = Engine::GetElapsedTime();
    glUniform1f(glGetUniformLocation(shader->program, "time"), time);

    glUniform1i(glGetUniformLocation(shader->program, "deformate"), deformate);
    glUniform1i(glGetUniformLocation(shader->program, "isTerrain"), isTerrain);
    glUniform1i(glGetUniformLocation(shader->program, "isSun"), isSun);

    int light_position = glGetUniformLocation(shader->program, "light_position");
    glUniform3fv(light_position, 5, glm::value_ptr(lightPosition[0]));

    int light_color = glGetUniformLocation(shader->program, "light_color");
    glUniform3fv(light_color, 5, glm::value_ptr(lightColor[0]));

    int light_direction = glGetUniformLocation(shader->program, "light_direction");
    glUniform3fv(light_direction, 1, glm::value_ptr(glm::vec3(0, -1, 0)));

    glm::vec3 eyePosition = GetSceneCamera()->m_transform->GetWorldPosition();
    int eye_position = glGetUniformLocation(shader->program, "eye_position");
    glUniform3f(eye_position, eyePosition.x, eyePosition.y, eyePosition.z);

    int material_shininess = glGetUniformLocation(shader->program, "material_shininess");
    glUniform1i(material_shininess, materialShininess);

    int material_kd = glGetUniformLocation(shader->program, "material_kd");
    glUniform1f(material_kd, materialKd);

    int material_ks = glGetUniformLocation(shader->program, "material_ks");
    glUniform1f(material_ks, materialKs);

    glActiveTexture(GL_TEXTURE0);

    // bind the texture1 ID
    glBindTexture(GL_TEXTURE_2D, mapTextures["h_map"]->GetTextureID());

    // send theuniform value
    glUniform1i(glGetUniformLocation(shader->program, "h_map"), 0);

    if (texture1)
    {
        // activate texture location 1
        glActiveTexture(GL_TEXTURE1);
        // bind the texture1 ID
        glBindTexture(GL_TEXTURE_2D, texture1->GetTextureID());
        // send theuniform value
        glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 1);
    }

    // activate texture location 2
    glActiveTexture(GL_TEXTURE2);
    // bind the texture1 ID
    glBindTexture(GL_TEXTURE_2D, mapTextures["ground_t2"]->GetTextureID());
    // send theuniform value
    glUniform1i(glGetUniformLocation(shader->program, "texture_2"), 2);

    // Draw the object
    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElements(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0);
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Tema3::OnInputUpdate(float deltaTime, int mods)
{
    if (!window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        glm::vec3 up = glm::vec3(0, 1, 0);
        glm::vec3 right = GetSceneCamera()->m_transform->GetLocalOXVector();
        glm::vec3 forward = GetSceneCamera()->m_transform->GetLocalOZVector();
        forward = glm::normalize(glm::vec3(forward.x, 0, forward.z));
    }
}


void Tema3::OnKeyPress(int key, int mods)
{
    // Add key press event
}


void Tema3::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema3::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Tema3::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Tema3::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema3::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema3::OnWindowResize(int width, int height)
{
}
