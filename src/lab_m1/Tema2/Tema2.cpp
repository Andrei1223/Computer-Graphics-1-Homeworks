#include "lab_m1/Tema2/Tema2.h"

#include <vector>
#include <string>
#include <iostream>
#include <glm/gtx/rotate_vector.hpp>

using namespace std;
using namespace m1;

GLuint VAO, VBO;


Tema2::Tema2()
{
}


Tema2::~Tema2()
{
    for (Frame *f : savedPath)
        delete f;
    
    for (Frame *f : currentPath)
        delete f;
    
    delete playerDrone;
    delete terrain;
}


void Tema2::Init()
{
    // create the drone
    playerDrone = new Drone(new Camera());

    terrain = new Terrain();

    // set the initial coords of the player drone
    playerDrone->camera->Set(Constants2::DRONE_STARTING_POSITION, glm::vec3(2.5f, 4, 1), glm::vec3(0, 1, 0));

    Mesh* mesh = new Mesh("terrainGrid");
    mesh->InitFromData(terrain->getVertices(), terrain->getIndices());
    meshes[mesh->GetMeshID()] = mesh;

    terrain->generateObstacles(Constants2::MAP_NUM_TREES, Constants2::MAP_NUM_HOUSES);

    terrain->generatesGates(Constants2::MAP_NUM_GATES);

    // create the mesh for the tree
    {
        Mesh* mesh = new Mesh("tree");
        mesh->InitFromData(Tree::getVertices(), Tree::getIndices());
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("house");
        mesh->InitFromData(House::getVertices(), House::getIndices());
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("sphere");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("normal_gate");
        mesh->InitFromData(Gate::getNormalVertices(), Gate::getIndices());
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("next_gate");
        mesh->InitFromData(Gate::getNextVertices(), Gate::getIndices());
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("drone");
        mesh->InitFromData(Drone::getVertices(), Drone::getIndices());
        meshes[mesh->GetMeshID()] = mesh;
    }

    // create the arrow mesh
    {
        glm::vec3 color = glm::vec3(0, 0.6f, 0);
        float base_width = 0.5f, width = 1.0f, base_height = 0.6f, height = 1.0f;
        float oy_height = 0.2f;
        vector<VertexFormat> vertices
        {
            // 0
            VertexFormat(glm::vec3(-base_width / 2.0f, 0, -height / 2.0f), glm::vec3(1, 0, 0), color),
            // 1
            VertexFormat(glm::vec3(base_width / 2.0f, 0, -height / 2.0f), glm::vec3(1, 0, 0), color),
            // 2
            VertexFormat(glm::vec3(base_width / 2.0f, 0, base_height), glm::vec3(1, 0, 0), color),
            // 3
            VertexFormat(glm::vec3(width / 2.0f, 0, base_height), glm::vec3(1, 0, 0), color),
            // 4
            VertexFormat(glm::vec3(0, 0, height), glm::vec3(1, 0, 0), color),
            // 5
            VertexFormat(glm::vec3(-width / 2.0f, 0, base_height), glm::vec3(1, 0, 0), color),
            // 6
            VertexFormat(glm::vec3(-base_width / 2.0f, 0, base_height), glm::vec3(1, 0, 0), color),

            // 7
            VertexFormat(glm::vec3(-base_width / 2.0f, oy_height, -height / 2.0f), glm::vec3(1, 0, 0), color),
            // 8
            VertexFormat(glm::vec3(base_width / 2.0f, oy_height, -height / 2.0f), glm::vec3(1, 0, 0), color),
            // 9
            VertexFormat(glm::vec3(base_width / 2.0f, oy_height, base_height), glm::vec3(1, 0, 0), color),
            // 10
            VertexFormat(glm::vec3(width / 2.0f, oy_height, base_height), glm::vec3(1, 0, 0), color),
            // 11
            VertexFormat(glm::vec3(0, oy_height, height), glm::vec3(1, 0, 0), color),
            // 12
            VertexFormat(glm::vec3(-width / 2.0f, oy_height, base_height), glm::vec3(1, 0, 0), color),
            // 13
            VertexFormat(glm::vec3(-base_width / 2.0f, oy_height, base_height), glm::vec3(1, 0, 0), color)
        };

        vector<unsigned int> indices =
        {
            0, 1, 2,        2, 6, 0,
            5, 3, 4,

            7, 8, 9,        9, 13, 7,
            12, 10, 11,

            0, 1, 8,        8, 7, 0,
            1, 2, 9,        9, 8, 1,
            2, 3, 10,       10, 9, 2,
            3, 4, 11,       11, 10, 3,
            4, 5, 12,       12, 11, 4,
            5, 6, 13,       13, 12, 5,
            6, 0, 7,        7, 13, 6,
        };

        Mesh* mesh = new Mesh("arrow");
        mesh->InitFromData(vertices, indices);
        meshes[mesh->GetMeshID()] = mesh;
    }

    // create the propeller mesh
    {
        glm::vec3 color = glm::vec3((float) 189 / 256.0f, (float) 183 / 256.0f, (float) 15 / 256.0f);
        float lengthOX = 0.3f, lengthOY = 0.3f, lengthOZ = 0.6f;
        vector<VertexFormat> vertices
        {
            // 0
            VertexFormat(glm::vec3(-lengthOX / 2.0, 0, -lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),
            // 1
            VertexFormat(glm::vec3(lengthOX / 2.0, 0, -lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),
            // 2
            VertexFormat(glm::vec3(lengthOX / 2.0, 0, lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),
            // 3
            VertexFormat(glm::vec3(-lengthOX / 2.0, 0, lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),

            // 4
            VertexFormat(glm::vec3(-lengthOX / 2.0, lengthOY, -lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),
            // 5
            VertexFormat(glm::vec3(lengthOX / 2.0, lengthOY, -lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),
            // 6
            VertexFormat(glm::vec3(lengthOX / 2.0, lengthOY, lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),
            // 7
            VertexFormat(glm::vec3(-lengthOX / 2.0, lengthOY, lengthOZ / 2.0f), glm::vec3(1, 0, 0), color),

        };

        vector<unsigned int> indices =
        {
            0, 1, 2,        2, 3, 0,
            4, 5, 6,        6, 7, 0,

            0, 1, 5,        5, 4, 0,
            1, 2, 6,        6, 5, 1,
            2, 3, 7,        7, 6, 2,
            0, 3, 7,        7, 4, 0,
        };

        Mesh* mesh = new Mesh("propeller");
        mesh->InitFromData(vertices, indices);
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shader *shader = new Shader("terrainShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "TerrainVertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "TerrainFragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader *shader = new Shader("textShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "TextVertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "TextFragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // create the minimap
    glm::ivec2 resolution = window->GetResolution();
    minimap = new Minimap(50, 1050, resolution.x / 4.f, resolution.y / 4.f);

    render_text_setup();

    projectionMatrix = glm::perspective(RADIANS(60), window->props.aspectRatio, 0.01f, 200.0f);
    viewMatrix = playerDrone->camera->GetViewMatrix();
}


void Tema2::FrameStart()
{
    // clears the color buffer (using the previously set color) and depth buffer
    auto skyColor = Constants2::MAP_SKY_COLOR;
    glClearColor(skyColor.x, skyColor.y, skyColor.z, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Tema2::addArrow()
{
    auto aux = playerDrone->camera->TranslateForward(1.7f, false, playerDrone->camera->getDronePosition());
    aux = playerDrone->camera->TranslateUpward(-0.5f, false, aux);

    glm::vec3 destination = terrain->getNextGatePos();
    glm::vec3 source = aux;

    // compute the direction to the next gate
    glm::vec3 direction = glm::normalize(destination - source);

    glm::vec3 defaultDirection = glm::vec3(0, 0, 1);
    glm::vec3 axis = glm::normalize(glm::cross(defaultDirection, direction));

    // angle between the vectors
    float angle = glm::acos(glm::dot(defaultDirection, direction));

    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, aux);
    // rotate the arrow to match the direction of the next gate
    modelMatrix = glm::rotate(modelMatrix, angle, axis);
    modelMatrix = glm::scale(modelMatrix, glm::vec3(0.25));
    RenderMesh(meshes["arrow"], shaders["VertexNormal"], modelMatrix);
}


void Tema2::updateTerrain(float deltaTimeSeconds)
{
    // draw the terrain and all that it is on it(the obstacles)
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // render the field
    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, glm::vec3(Constants2::MAP_X, Constants2::MAP_Y, Constants2::MAP_Z));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(1));
    isTerrain = true;
    RenderComplexMesh(meshes["terrainGrid"], shaders["terrainShader"], modelMatrix, glm::vec3(0.5f, 0.5f, 0.5f));
    isTerrain = false;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // draw the obstacles
    for (Obstacle *o : terrain->obstacles) {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(o->x, o->y, o->z));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(o->width, o->height, o->width));

        // check if the object is a tree
        if (typeid(*o) == typeid(Tree)) {
            RenderComplexMesh(meshes["tree"], shaders["terrainShader"], modelMatrix, glm::vec3(0.5f, 0.5f, 0.5f));

            // render the shadow for the tree
            RenderComplexMesh(meshes["tree"], shaders["terrainShader"], modelMatrix, glm::vec3(0.5f, 0.5f, 0.5f), true);

        } else if (typeid(*o) == typeid(House)) {
            RenderComplexMesh(meshes["house"], shaders["terrainShader"], modelMatrix, glm::vec3(0.5f, 0.5f, 0.5f));
        }
    }

    // draw the gates
    for (Gate *g : terrain->gates) {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, g->getPosition());
        if (g->isNextGate)
            RenderMesh(meshes["next_gate"], shaders["VertexNormal"], modelMatrix);
        else
            RenderMesh(meshes["normal_gate"], shaders["VertexNormal"], modelMatrix);
    }
}

/*
    function that updates and draws the drone onto the screen
*/
void Tema2::updateDrone(Drone *drone, float deltaTimeSeconds)
{
    glm::vec3 scale_factor = Constants2::DRONE_PROPELLER_SCALE;
    float scale = 1.0f;
    // move the drone
    drone->incrementPropellerAngle(deltaTimeSeconds * Constants2::DRONE_PROPELLER_SPEED);

    glm::mat4 modelMatrix;

    auto currentAngle = playerDrone->getCurrentAngles();

    // render the propellers bigger on minimap
    if (renderMinimap) {
        scale_factor *= Constants2::MINIMAP_DRONE_SCALE;
        scale = Constants2::MINIMAP_DRONE_SCALE;
    }

    // render all the propellers for the drone
    for (int i = 0; i < 4; i++) {
        // first rotate the propeller center
        auto aux = glm::rotate(Drone::getPropellerPostion(i) * scale, currentAngle.y, glm::vec3(0, 1, 0));
        aux = glm::rotate(aux, currentAngle.x, playerDrone->camera->right);
        aux = glm::rotate(aux, currentAngle.z, playerDrone->camera->forward);

        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, drone->camera->getDronePosition() + aux);
        modelMatrix = glm::rotate(modelMatrix, drone->getPropellerAngle(), glm::vec3(0, 1, 0));
        modelMatrix = glm::scale(modelMatrix, scale_factor);
        RenderMesh(meshes["propeller"], shaders["VertexNormal"], modelMatrix);
    }
}

void Tema2::RenderText(std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color)
{
    Shader *TextShader = shaders["textShader"];

	//this->TextShader.Use();
	if (TextShader)
	{
		glUseProgram(TextShader->program);
		CheckOpenGLError();
	}
 
	int loc_textColor = glGetUniformLocation(TextShader->program, "textColor");
	glUniform3f(loc_textColor, color.r, color.g, color.b);
	//this->TextShader.SetVector3f("textColor", color);

    glm::mat4 projection = glm::ortho(0.0f, window->GetResolution().y * 1.0f, 0.0f, window->GetResolution().y * 1.0f);
    int projectionLoc = glGetUniformLocation(TextShader->program, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    glActiveTexture(GL_TEXTURE0);
	glBindVertexArray(VAO);
 
	// Iterate through all characters
	std::string::const_iterator c;
	for (c = text.begin(); c != text.end(); c++)
	{
		Character ch = Characters[*c];
 
		GLfloat xpos = x + ch.Bearing.x * scale;
		//GLfloat ypos = y + (this->Characters['H'].Bearing.y - ch.Bearing.y) * scale;
        GLfloat ypos = y - (ch.Size.y - ch.Bearing.y) * scale;


		GLfloat w = ch.Size.x * scale;
		GLfloat h = ch.Size.y * scale;
		// Update VBO for each character
		GLfloat vertices[6][4] = {
			{ xpos,     ypos + h,   0.0, 1.0 },
			{ xpos + w, ypos,       1.0, 0.0 },
			{ xpos,     ypos,       0.0, 0.0 },
 
			{ xpos,     ypos + h,   0.0, 1.0 },
			{ xpos + w, ypos + h,   1.0, 1.0 },
			{ xpos + w, ypos,       1.0, 0.0 }
		};
		// Render glyph texture over quad
		glBindTexture(GL_TEXTURE_2D, ch.TextureID);
		// Update content of VBO memory
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Be sure to use glBufferSubData and not glBufferData
 
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		// Render quad
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glDrawArrays(GL_TRIANGLES, 0, 6);
		glDisable(GL_BLEND);
		// Now advance cursors for next glyph
		x += (ch.Advance >> 6) * scale;
	}
	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);
}


void Tema2::render_text_setup()
{
    // path to the font file
    std::string font = PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "font.ttf");

    // initialize and load the FreeType library
    FT_Library ft;
    if (FT_Init_FreeType(&ft)) 
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;

    FT_Face face;
    if (FT_New_Face(ft, font.c_str(), 0, &face)) 
        std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;

    // set size to load glyphs as
    FT_Set_Pixel_Sizes(face, 50, 50);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (GLubyte c = 0; c < 128; c++) {
        // load character glyph
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
            continue;
        }
        // generate texture
        GLuint texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            face->glyph->bitmap.width,
            face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            face->glyph->bitmap.buffer
        );

        // set texture options
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // store character for later use
        Character character = {
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
            static_cast<GLuint>(face->glyph->advance.x)
        };
        Characters.insert(std::pair<GLchar, Character>(c, character));
    }
    glBindTexture(GL_TEXTURE_2D, 0);

    // generate VAO and VBO for text rendering
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Tema2::updateRaceStats(float deltaTimeSeconds)
{
    if (!isRace)
        return;

    float timer = Engine::GetElapsedTime() - referenceTime;

    timer = round(timer * 100.0f) / 100.0f;

    // render the time that has passed since the race started
    string s = "Timer: " + to_string(timer).substr(0, 5);
    RenderText(s, 1170, 1350, 0.5f, glm::vec3(1, 1, 1));

    // render the number of gates left
    s = "Remaining gates: " + to_string(this->numberOfGates) + "/" + to_string(Constants2::MAP_NUM_GATES);
    RenderText(s, 1100, 1300, 0.5f, glm::vec3(1, 1, 1));

    float bestTimeAux = bestTime;

    if (bestTimeAux != MAXFLOAT) {
        bestTimeAux = round(bestTimeAux * 100.0f) / 100.0f;

        // add time to beat
        s = "Time to beat: " + to_string(bestTimeAux).substr(0, 5);
        RenderText(s, 1100, 1250, 0.5f, glm::vec3(1, 1, 1));
    }

    // render the arrow onto the screen
    addArrow();
}

void Tema2::updatePlayer(float deltaTimeSeconds)
{
    float scale_factor = 1.0f;
    glm::mat4 modelMatrix;

    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, playerDrone->camera->getDronePosition());
    modelMatrix = glm::rotate(modelMatrix, playerDrone->getAngles().y, glm::vec3(0, 1, 0));
    modelMatrix = glm::rotate(modelMatrix, playerDrone->getAngles().x, glm::vec3(-0.5f, 0, -0.5f));
    modelMatrix = glm::rotate(modelMatrix, playerDrone->getAngles().z, glm::vec3(-0.5f, 0, 0.5f));

    // render the drone on the minimap bigger
    if (renderMinimap) {
        scale_factor = Constants2::MINIMAP_DRONE_SCALE;
    }

    modelMatrix = glm::scale(modelMatrix, glm::vec3(scale_factor));
    RenderMesh(meshes["drone"], shaders["VertexNormal"], modelMatrix);

    updateDrone(playerDrone, deltaTimeSeconds);
}

float inertieOZ = 0.0f, inertieOX = 0.0f;
float inertiaDirOZ = 0.0f, inertiaDirOX = 0.0f;

void Tema2::updateDronePosition(float deltaTimeSeconds)
{
    float rotationAngle_OX, rotationAngle_OY, rotationAngle_OZ;
    float currentAngle_OX, currentAngle_OY, currentAngle_OZ;

    rotationAngle_OX = playerDrone->getAngles().x;
    rotationAngle_OY = playerDrone->getAngles().y;
    rotationAngle_OZ = playerDrone->getAngles().z;

    currentAngle_OX = playerDrone->getCurrentAngles().x;
    currentAngle_OY = playerDrone->getCurrentAngles().y;
    currentAngle_OZ = playerDrone->getCurrentAngles().z;

    if (terrain->isCollision(playerDrone->camera->getDronePosition(), playerDrone->getRadius())) {
        oyDirection *= -1;

        if (playerDrone->thrust <= 0.0f)
            playerDrone->thrust = 4.5f;
    }
        

    // apply gravity if the object is in the air and no thrust is beeing applied
    if (!terrain->isCollision(playerDrone->camera->getDronePosition(), playerDrone->getRadius()) &&
        !window->KeyHold(GLFW_KEY_W)) {
            playerDrone->thrust -= Constants2::GRAVITY * deltaTimeSeconds * 0.3f;
        }
    else if (terrain->isCollision(playerDrone->camera->getDronePosition(), playerDrone->getRadius()))
        if (playerDrone->thrust < 0)
            playerDrone->thrust = 0.0f;

    float sensivity = 0.5f / 5;

    if (playerDrone->thrust > Constants2::DRONE_MAX_THRUST)
        playerDrone->thrust = Constants2::DRONE_MAX_THRUST;

    /*
        for the OX rotation
    */
    if (!Drone::isAngleEqual(currentAngle_OX, rotationAngle_OX))
        playerDrone->incrementCurrentAngles(glm::vec3(rotationAngle_OX - currentAngle_OX, 0, 0));

    // arrow up/down
    if (rotationAngle_OX > 0) {
        if (rotationAngle_OX - deltaTimeSeconds * 2 * sensivity > 0) {
            // change only if the up key is not pressed
            if (!window->KeyHold(GLFW_KEY_UP))
                playerDrone->incrementAngles(glm::vec3(-deltaTimeSeconds * 2 * sensivity, 0, 0));
        }
    } else {
        if (rotationAngle_OX + deltaTimeSeconds * 2 * sensivity < 0) {
            // change only if the down key is not pressed
            if (!window->KeyHold(GLFW_KEY_DOWN))
                playerDrone->incrementAngles(glm::vec3(deltaTimeSeconds * 2 * sensivity, 0, 0));
        }
    }

    auto nextPos = playerDrone->moveOX(0.1f, oxDirection, oyDirection, ozDirection, false);
    
    if (!terrain->isCollision(nextPos, playerDrone->getRadius())) {
        if (inertieOX > 0.0f) {
            inertieOX -= deltaTimeSeconds;

            if (inertieOX < 0.0f) {
                inertieOX = 0.0f;
                oxDirection = 0.0f;
                if (playerDrone->thrust > 0.0f)
                    playerDrone->thrust = glm::sqrt(playerDrone->thrust);
            }
            playerDrone->moveOX(deltaTimeSeconds, inertiaDirOX, oyDirection, ozDirection);
        } else {
            playerDrone->moveOX(deltaTimeSeconds, oxDirection, oyDirection, ozDirection);
        }
    } else {
        //oxDirection *= -1;
        inertiaDirOX = oxDirection * -1;
        inertieOX = 1.0f;
        playerDrone->moveOX(deltaTimeSeconds, inertiaDirOX, oyDirection, ozDirection);
    }

    /*
        for the OZ rotation
    */

    // rotate the camera
    if (!Drone::isAngleEqual(currentAngle_OZ, rotationAngle_OZ))
        playerDrone->incrementCurrentAngles(glm::vec3(0, 0, rotationAngle_OZ - currentAngle_OZ));

    // arrow left/right

    // decrement the angle on each frame
    if (rotationAngle_OZ > 0) {
        if (rotationAngle_OZ - deltaTimeSeconds * 2 * sensivity > 0) {

            // change only if the up key is not pressed
            if (!window->KeyHold(GLFW_KEY_RIGHT))
                playerDrone->incrementAngles(glm::vec3(0, 0, -deltaTimeSeconds * 2 * sensivity));
        }
    } else {
        if (rotationAngle_OZ + deltaTimeSeconds * 2 * sensivity < 0) {

            // change only if the down key is not pressed
            if (!window->KeyHold(GLFW_KEY_LEFT))
                playerDrone->incrementAngles(glm::vec3(0, 0, deltaTimeSeconds * 2 * sensivity));
        }
    }

    // TODO change something is wrogn. no collision
    nextPos = playerDrone->moveOZ(0.01f, oxDirection, oyDirection, ozDirection, false);

    if (!terrain->isCollision(nextPos, playerDrone->getRadius())) {
        if (inertieOZ > 0.0f) {
            inertieOZ -= deltaTimeSeconds;

            if (inertieOZ < 0.0f) {
                inertieOZ = 0.0f;
                ozDirection = 0.0f;
                if (playerDrone->thrust > 0.0f)
                    playerDrone->thrust = glm::sqrt(playerDrone->thrust);
            }
            playerDrone->moveOZ(deltaTimeSeconds, oxDirection, oyDirection, inertiaDirOZ);
        } else {
            playerDrone->moveOZ(deltaTimeSeconds, oxDirection, oyDirection, ozDirection);
        }

        
    } else {
        //ozDirection *= -1;
        inertieOZ = 1.0f;
        inertiaDirOZ = ozDirection * -1;
        playerDrone->moveOZ(deltaTimeSeconds, oxDirection, oyDirection, inertiaDirOZ);
    }

    /*
        for the OY rotation
    */
    if (!Drone::isAngleEqual(currentAngle_OY, rotationAngle_OY)) {
        playerDrone->camera->Rotate_Y(rotationAngle_OY - currentAngle_OY);

        playerDrone->incrementCurrentAngles(glm::vec3(0, rotationAngle_OY - currentAngle_OY, 0));
    }
}

void Tema2::Update(float deltaTimeSeconds)
{
    // check collision with the interior of the gates
    if (terrain->troughAGate(playerDrone->camera->getDronePosition())) {
        numberOfGates++;

        if (numberOfGates == Constants2::MAP_NUM_GATES) {
            std::cout << "finish\n";
            finishRun();
            std::cout << "finish\n";
        }
            
    }

    glm::ivec2 resolution = window->GetResolution();

    /*
        render the main scene with the standard perspective projection
    */
    glViewport(0, 0, resolution.x, resolution.y);

    saveFrame(deltaTimeSeconds);
    replayRun(deltaTimeSeconds);

    updateDronePosition(deltaTimeSeconds);

    viewMatrix = playerDrone->camera->GetViewMatrix();

    // draw the main terrain and objects
    updateTerrain(deltaTimeSeconds);
    updatePlayer(deltaTimeSeconds);
    updateRaceStats(deltaTimeSeconds);

    /*
        render the minimap
    */
    glViewport(minimap->x, minimap->y, minimap->width, minimap->height);

    auto savedViewMatrix = viewMatrix, savedProjMatrix = projectionMatrix;

    float zoom = 20.0f;

    // set orthographic projection for the minimap
    projectionMatrix = glm::ortho(-zoom, zoom, -zoom, zoom, 0.01f, 500.0f);
    viewMatrix = glm::lookAt(
        playerDrone->camera->position + glm::vec3(0, 25.0f, 0),
        playerDrone->camera->position,
        glm::vec3(0, 0, 1)
    );

    // draw the terrain and objects in the minimap view
    updateTerrain(deltaTimeSeconds);

    // render the drone bigger on the minimap
    renderMinimap = true;
    updatePlayer(deltaTimeSeconds);
    renderMinimap = false;

    viewMatrix = savedViewMatrix;
    projectionMatrix = savedProjMatrix;
}

void Tema2::FrameEnd()
{
    //DrawCoordinateSystem(playerDrone->camera->GetViewMatrix(), projectionMatrix);
}

// function used to rernder simple objects using default shaders
void Tema2::RenderMesh(Mesh * mesh, Shader * shader, const glm::mat4 & modelMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    shader->Use();

    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}


void Tema2::RenderComplexMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::vec3& color, bool is_shadow)
{
    if (!mesh || !shader || !shader->GetProgramID())
        return;    

    // use the given shader program
    glUseProgram(shader->program);

    // bind model matrix
    GLint loc_model_matrix = glGetUniformLocation(shader->program, "model");
    glUniformMatrix4fv(loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // bind view matrix
    GLint loc_view_matrix = glGetUniformLocation(shader->program, "view");
    glUniformMatrix4fv(loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // bind projection matrix
    glm::mat4 projectionMatrix = this->projectionMatrix;
    GLint locProjection_matrix = glGetUniformLocation(shader->program, "projection");
    glUniformMatrix4fv(locProjection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    glm::vec3 color1 = glm::vec3(0.2891f, 0.125f, 0.0039f);
    GLint locColor1 = glGetUniformLocation(shader->program, "terrainColor1");
    glUniform3fv(locColor1, 1, glm::value_ptr(color1));

    glm::vec3 color2 = glm::vec3(0.1015f, 0.4267f, 0.0312f);
    GLint locColor2 = glGetUniformLocation(shader->program, "terrainColor2");
    glUniform3fv(locColor2, 1, glm::value_ptr(color2));

    GLint locColor3 = glGetUniformLocation(shader->program, "color");
    glUniform3fv(locColor3, 1, glm::value_ptr(color));

    GLint loc_is_shadow = glGetUniformLocation(shader->program, "isShadow");
    glUniform1i(loc_is_shadow, is_shadow);

    GLint locIsTerrain = glGetUniformLocation(shader->program, "isTerrain");
    glUniform1i(locIsTerrain, isTerrain);

    // send the player location
    GLint locPlayer = glGetUniformLocation(shader->program, "playerPosition");
    glUniform3fv(locPlayer, 1, glm::value_ptr(playerDrone->camera->getDronePosition()));

    // render the mesh
    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElements(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0);  // Render the mesh
}


void Tema2::OnInputUpdate(float deltaTime, int mods)
{
    float cameraSpeed = 7.0f * deltaTime;
    float sensivityOX = 0.5f;
    float sensivityOY = 0.5f;

    if (playerDrone->thrust < 0) {
        ozDirection = 0;
        oxDirection = 0;
    }

    // move the drone forward
    if (window->KeyHold(GLFW_KEY_W)) {
        // increment thrust value
        playerDrone->thrust += Constants2::DRONE_THRUST_SPEED * deltaTime;

        if (!window->KeyHold(GLFW_KEY_UP) && !window->KeyHold(GLFW_KEY_DOWN))
            oxDirection = 0.0f;

        if (!window->KeyHold(GLFW_KEY_LEFT) && !window->KeyHold(GLFW_KEY_RIGHT))
            ozDirection = 0.0f;
    }

    if (window->KeyHold(GLFW_KEY_S)) {
        oyDirection = -1;
        playerDrone->thrust -= Constants2::GRAVITY * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_A))
        playerDrone->incrementAngles(glm::vec3(0, deltaTime * 2 * sensivityOX, 0));

    if (window->KeyHold(GLFW_KEY_D))
        playerDrone->incrementAngles(glm::vec3(0, -deltaTime * 2 * sensivityOX, 0));

    if (window->KeyHold(GLFW_KEY_LEFT)) {
        if (playerDrone->thrust > 0.0f) {
            ozDirection = -1;
            oxDirection = 0;
            oyDirection = 0;
        }

        if (playerDrone->getAngles().z - deltaTime * 2 * sensivityOX > -Constants2::DRONE_MAX_ANGLE) {
            playerDrone->incrementAngles(glm::vec3(0, 0, -deltaTime * 2 * sensivityOX));
        }
    }


    if (window->KeyHold(GLFW_KEY_RIGHT)) {
        if (playerDrone->thrust > 0.0f) {
            ozDirection = 1;
            oxDirection = 0;
            oyDirection = 0;
        }

        if (playerDrone->getAngles().z + deltaTime * 2 * sensivityOX < Constants2::DRONE_MAX_ANGLE) {
            playerDrone->incrementAngles(glm::vec3(0, 0, deltaTime * 2 * sensivityOX));
        }
    }

    if (window->KeyHold(GLFW_KEY_UP)) {
        if (playerDrone->thrust > 0.0f) {
            oxDirection = 1;
            ozDirection = 0;
            oyDirection = 0;
        }
    
        if (playerDrone->getAngles().x + deltaTime * 2 * sensivityOX < Constants2::DRONE_MAX_ANGLE) {
            playerDrone->incrementAngles(glm::vec3(deltaTime * 2 * sensivityOX, 0, 0));
        }
    }

    if (window->KeyHold(GLFW_KEY_DOWN)) {
        if (playerDrone->thrust > 0.0f) {
            oxDirection = -1;
            ozDirection = 0;
            oyDirection = 0;
        }

        if (playerDrone->getAngles().x - deltaTime * 2 * sensivityOX > -Constants2::DRONE_MAX_ANGLE) {
            playerDrone->incrementAngles(glm::vec3(-deltaTime * 2 * sensivityOX, 0, 0));
        }
    }
}

void Tema2::startRun()
{
    isRace = true;
    referenceTime = Engine::GetElapsedTime();
    numberOfGates = 0;
    currentFrameTime = 0.0f;
    replayFrameTime = 0.0f;
    replayFrameIndex = 0;
    currentPath.clear();

    // set all the other gates to false
    for (Gate *g : terrain->gates)
        g->isNextGate = false;

    // set a gate
    terrain->gates[0]->isNextGate = true;

    // teleport the drone to the starting position
    playerDrone->camera->setDronePosition(Constants2::DRONE_STARTING_POSITION);
    
    playerDrone->thrust = 0;
}

void Tema2::saveFrame(float deltaSeconds)
{
    // save the path only in a race
    if (!isRace)
        return;

    currentFrameTime += deltaSeconds;

    if (currentFrameTime >= Constants2::DELTA_TIME) {
        glm::vec3 angles = playerDrone->getCurrentAngles();

        // create the new frame object
        Frame *frame = new Frame(playerDrone->camera->getDronePosition(),
                                angles.x, angles.y, angles.z);
        
        // add the new frame
        currentPath.push_back(frame);

        // reset the contor
        currentFrameTime -= Constants2::DELTA_TIME;
    }
}

void Tema2::replayRun(float deltaSeconds)
{
    if (!isRace)
        return;

    replayFrameTime += deltaSeconds;

    // check if the replay has finished
    if (replayFrameIndex >= savedPath.size())
        return;

    auto frame = savedPath[replayFrameIndex];
    
    glm::mat4 modelMatrix;
    glm::vec3 scale_factor = Constants2::DRONE_PROPELLER_SCALE;

    // render the drone
    modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, frame->position);
    modelMatrix = glm::rotate(modelMatrix, frame->angleOY, glm::vec3(0, 1, 0));
    modelMatrix = glm::rotate(modelMatrix, frame->angleOX, glm::vec3(-0.5f, 0, -0.5f));
    modelMatrix = glm::rotate(modelMatrix, frame->angleOZ, glm::vec3(-0.5f, 0, 0.5f));
    RenderComplexMesh(meshes["drone"], shaders["terrainShader"], modelMatrix, Constants2::DRONE_OTHER_COLOR);

    // render the shadow for the drone
    RenderComplexMesh(meshes["drone"], shaders["terrainShader"], modelMatrix, Constants2::DRONE_OTHER_COLOR, true);

    for (int i = 0; i < 4; i++) {
        auto aux = glm::rotate(Drone::getPropellerPostion(i), frame->angleOY, glm::vec3(0, 1, 0));
        aux = glm::rotate(aux, frame->angleOX, playerDrone->camera->right);
        aux = glm::rotate(aux, frame->angleOZ, playerDrone->camera->forward);

        modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, frame->position + aux);
        modelMatrix = glm::rotate(modelMatrix, playerDrone->getPropellerAngle(), glm::vec3(0, 1, 0));
        modelMatrix = glm::scale(modelMatrix, scale_factor);
        RenderMesh(meshes["propeller"], shaders["VertexNormal"], modelMatrix);
    }

    // render the propellers of the drone
    if (replayFrameTime < Constants2::DELTA_TIME)
        return;

    replayFrameTime -= Constants2::DELTA_TIME;

    // increment the index
    replayFrameIndex++;
}

void Tema2::finishRun()
{
    float currentTime = Engine::GetElapsedTime() - referenceTime;

    isRace = false;

    /*
        save the path taken
    */
    if (currentTime < bestTime) {
        // free the memory for the saved path
        for (Frame *f : savedPath)
            delete f;
        
        savedPath = currentPath;
        bestTime = currentTime;

        std::cout << savedPath.size() << "\n";
    } else {
        // free the memory for the current path
        for (Frame *f : currentPath)
            delete f;
    }
}

void Tema2::OnKeyPress(int key, int mods)
{
    // change from a pov to another
    if (key == GLFW_KEY_B) {
        playerDrone->camera->ToggleViewMode();
    }

    // when pressing space a new run starts
    if (window->KeyHold(GLFW_KEY_SPACE) && 
        Engine::GetElapsedTime() - spaceKeyPressed >= Constants2::GAME_RESTART_RACE_DELAY) {

        // start or stop the race
        if (isRace == false)
            startRun();
        else
            finishRun();

        spaceKeyPressed = Engine::GetElapsedTime();
    }
}

void Tema2::OnKeyRelease(int key, int mods) {}
void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {}
void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {}
void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {}
void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}
void Tema2::OnWindowResize(int width, int height) {}
