#include <iostream>
#include <cmath>

// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

// Other Libs
#include "stb_image.h"

// GLM Mathematics
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Load Models
#include "SOIL2/SOIL2.h"

// Other includes
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include "Texture.h"

// Function prototypes
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();
void Animation();
void CrearObjeto(GLuint& VAO, GLuint& VBO, GLuint& EBO, GLfloat* vertices, GLuint* indices, int tamV, int tamI);
void CrearObjetoSkyBox(GLuint& VAO, GLuint& VBO, GLuint& EBO, GLfloat* vertices, GLuint* indices, int tamV, int tamI);
GLuint CargarTextura(const char* ruta);
void DibujarBarda(glm::vec3 posicion, float rotacionY, Shader& shader, GLuint VAO, GLuint textura, GLint modelLoc);

// Window dimensions
const GLuint WIDTH = 800, HEIGHT = 600;
int SCREEN_WIDTH, SCREEN_HEIGHT;

// Camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
GLfloat lastX = WIDTH / 2.0;
GLfloat lastY = HEIGHT / 2.0;
bool keys[1024];
bool firstMouse = true;

// Light attributes
glm::vec3 pointLightPositions[] = {
    glm::vec3(0.0f, 2.0f, 0.0f)
};

// Deltatime
GLfloat deltaTime = 0.0f;
GLfloat lastFrame = 0.0f;

// Animación puerta
bool puertaAbierta = false;   // Estado lógico: abierta o cerrada
float rotPuerta = 0.0f;       // Ángulo actual
float velocidadPuerta = 1.0f; // Velocidad de apertura (grados por frame)

int main()
{
    // Init GLFW
    glfwInit();

    // Create a GLFWwindow object
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Proyecto", nullptr, nullptr);
    if (nullptr == window)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwGetFramebufferSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);

    // Callbacks
    glfwSetKeyCallback(window, KeyCallback);
    glfwSetCursorPosCallback(window, MouseCallback);

    glewExperimental = GL_TRUE;
    if (GLEW_OK != glewInit())
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return EXIT_FAILURE;
    }

    // Viewport
    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    Shader lightingShader("Shader/lighting.vs", "Shader/lighting.frag");
    Shader skyboxShader("Shader/SkyBox.vs", "Shader/SkyBox.frag");

    // Models 
    Model Piso((char*)"Models/piso4.obj");
    Model Arco((char*)"Models/arco2.obj");
    Model PuertaDer((char*)"Models/puertader.obj");
    Model PuertaIzq((char*)"Models/puertaizq.obj");

	// Skybox
    GLfloat skyboxVertices[] = {
        // Positions
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
        1.0f,  1.0f, -1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        1.0f, -1.0f,  1.0f
    };

    GLuint skyboxIndices[] =
    {  // Note that we start from 0!
        0,1,2,3,
        4,5,6,7,
        8,9,10,11,
        12,13,14,15,
        16,17,18,19,
        20,21,22,23,
        24,25,26,27,
        28,29,30,31,
        32,33,34,35
    };

    GLuint skyboxVAO, skyboxVBO, skyboxEBO;
    CrearObjetoSkyBox(skyboxVAO, skyboxVBO, skyboxEBO, skyboxVertices, skyboxIndices, sizeof(skyboxVertices), sizeof(skyboxIndices));
	vector < const GLchar*> faces;
    faces.push_back("SkyBox/right.jpg");
    faces.push_back("SkyBox/left.jpg");
    faces.push_back("SkyBox/top.jpg");
    faces.push_back("SkyBox/bottom.jpg");
    faces.push_back("SkyBox/back.jpg");
    faces.push_back("SkyBox/front.jpg");
    GLuint cubemapTexture = TextureLoading::LoadCubemap(faces);

    // --- BARDA ---
    GLfloat bardaVertices[] = {
        // x      y      z      u     v      nx    ny    nz

        // Frente (+Z)
        -0.5f, 0.0f,  0.5f,   0.0f, 0.0f,   0.0f, 0.0f, 1.0f,
         0.5f, 0.0f,  0.5f,   1.0f, 0.0f,   0.0f, 0.0f, 1.0f,
         0.5f, 1.0f,  0.5f,   1.0f, 1.0f,   0.0f, 0.0f, 1.0f,
        -0.5f, 1.0f,  0.5f,   0.0f, 1.0f,   0.0f, 0.0f, 1.0f,

        // Atrás (-Z)
        -0.5f, 0.0f, -0.5f,   1.0f, 0.0f,   0.0f, 0.0f,-1.0f,
         0.5f, 0.0f, -0.5f,   0.0f, 0.0f,   0.0f, 0.0f,-1.0f,
         0.5f, 1.0f, -0.5f,   0.0f, 1.0f,   0.0f, 0.0f,-1.0f,
        -0.5f, 1.0f, -0.5f,   1.0f, 1.0f,   0.0f, 0.0f,-1.0f,

        // Izquierda (-X)
        -0.5f, 0.0f, -0.5f,   0.0f, 0.0f,  -1.0f, 0.0f, 0.0f,
        -0.5f, 0.0f,  0.5f,   1.0f, 0.0f,  -1.0f, 0.0f, 0.0f,
        -0.5f, 1.0f,  0.5f,   1.0f, 1.0f,  -1.0f, 0.0f, 0.0f,
        -0.5f, 1.0f, -0.5f,   0.0f, 1.0f,  -1.0f, 0.0f, 0.0f,

        // Derecha (+X)
         0.5f, 0.0f, -0.5f,   1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
         0.5f, 0.0f,  0.5f,   0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
         0.5f, 1.0f,  0.5f,   0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
         0.5f, 1.0f, -0.5f,   1.0f, 1.0f,   1.0f, 0.0f, 0.0f,

         // Top (+Y)
         -0.5f, 1.0f,  0.5f,   0.0f, 0.0f,   0.0f, 1.0f, 0.0f,
          0.5f, 1.0f,  0.5f,   1.0f, 0.0f,   0.0f, 1.0f, 0.0f,
          0.5f, 1.0f, -0.5f,   1.0f, 1.0f,   0.0f, 1.0f, 0.0f,
         -0.5f, 1.0f, -0.5f,   0.0f, 1.0f,   0.0f, 1.0f, 0.0f,

         // Bottom (-Y)
         -0.5f, 0.0f,  0.5f,   0.0f, 1.0f,   0.0f,-1.0f, 0.0f,
          0.5f, 0.0f,  0.5f,   1.0f, 1.0f,   0.0f,-1.0f, 0.0f,
          0.5f, 0.0f, -0.5f,   1.0f, 0.0f,   0.0f,-1.0f, 0.0f,
         -0.5f, 0.0f, -0.5f,   0.0f, 0.0f,   0.0f,-1.0f, 0.0f
    };

    GLuint bardaIndices[] = {
        0, 1, 2,   0, 2, 3,      // Frente
        5, 4, 7,   5, 7, 6,      // Atrás
        8, 9,10,   8,10,11,      // Izquierda
        13,12,15,  13,15,14,     // Derecha
        16,17,18,  16,18,19,     // Top
        21,20,22,  22,20,23      // Bottom
    };

    GLuint bardaVAO, bardaVBO, bardaEBO;
    CrearObjeto(bardaVAO, bardaVBO, bardaEBO, bardaVertices, bardaIndices, sizeof(bardaVertices), sizeof(bardaIndices));
    GLuint bardaTextura = CargarTextura("Textures/brick.png");

    glm::mat4 projection = glm::perspective(camera.GetZoom(), (GLfloat)SCREEN_WIDTH / (GLfloat)SCREEN_HEIGHT, 0.1f, 100.0f);

    // Game loop
    while (!glfwWindowShouldClose(window))
    {
        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glfwPollEvents();
        DoMovement();
        Animation();

        // Clear
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);

        // Shaders
        lightingShader.Use();
        glUniform1i(glGetUniformLocation(lightingShader.Program, "diffuse"), 0);

        GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
        glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

        // Luz direccional
        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), -0.2f, -1.0f, -0.3f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), 0.6f, 0.6f, 0.6f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), 0.6f, 0.6f, 0.6f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 0.3f, 0.3f, 0.3f);

        // Luz puntual estática
        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].position"),
            pointLightPositions[0].x, pointLightPositions[0].y, pointLightPositions[0].z);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].ambient"), 0.8f, 0.8f, 0.8f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].diffuse"), 0.8f, 0.8f, 0.8f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].specular"), 1.0f, 1.0f, 1.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].constant"), 1.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].linear"), 0.045f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].quadratic"), 0.075f);

        // Spotlight (linterna cámara)
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.position"),
            camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.direction"),
            camera.GetFront().x, camera.GetFront().y, camera.GetFront().z);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.ambient"), 0.2f, 0.2f, 0.8f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.diffuse"), 0.2f, 0.2f, 0.8f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.specular"), 0.0f, 0.0f, 0.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.constant"), 1.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.linear"), 0.3f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.quadratic"), 0.7f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.cutOff"), glm::cos(glm::radians(12.0f)));
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.outerCutOff"), glm::cos(glm::radians(18.0f)));

        // Material
        glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 5.0f);

        // Matrices
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 model(1.0f);
        GLint modelLoc = glGetUniformLocation(lightingShader.Program, "model");
        GLint viewLoc = glGetUniformLocation(lightingShader.Program, "view");
        GLint projLoc = glGetUniformLocation(lightingShader.Program, "projection");

        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        // --- Dibuja la barda ---
        for (float x = -30.0f; x <= 30.0f; x += 1.0f)
        {
            // MURO FRONTAL
            DibujarBarda(glm::vec3(x, -0.35f, -30.0f), 0.0f, lightingShader, bardaVAO, bardaTextura, modelLoc);

            // 2. MURO TRASERO

            // Condición para el hueco
            if (x >= -1.0f && x <= 1.0f)
            {
            }
            else
            {
                // Si NO estamos en el hueco, dibujamos el segmento de barda trasero.
                DibujarBarda(glm::vec3(x, -0.35f, 30.0f), 0.0f, lightingShader, bardaVAO, bardaTextura, modelLoc);
            }
        }

        // MUROS LATERALES
        for (float z = -29.0f; z <= 29.0f; z += 1.0f)
        {
            // Izquierda 
            DibujarBarda(glm::vec3(-30.0f, -0.35f, z), 90.0f, lightingShader, bardaVAO, bardaTextura, modelLoc);

            // Derecha 
            DibujarBarda(glm::vec3(30.0f, -0.35f, z), 90.0f, lightingShader, bardaVAO, bardaTextura, modelLoc);
        }

        // Piso
        glm::mat4 modelPiso = glm::mat4(1.0f);
        modelPiso = glm::translate(modelPiso, glm::vec3(0.0f, 0.0f, 0.0f));
        modelPiso = glm::scale(modelPiso, glm::vec3(1.05f, 1.05f, 1.05f));     
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelPiso));
        Piso.Draw(lightingShader);

        // Arco
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        Arco.Draw(lightingShader);

		// Puertas
        // Puerta derecha (bisagra lateral derecha, abre hacia dentro)
        glm::mat4 modelPuertaDer = glm::mat4(1.0f);
        modelPuertaDer = glm::translate(modelPuertaDer, glm::vec3(1.433277f, 0.0f, 27.45f));
        modelPuertaDer = glm::rotate(modelPuertaDer, glm::radians(-rotPuerta), glm::vec3(0.0f, 1.0f, 0.0f));
        modelPuertaDer = glm::translate(modelPuertaDer, glm::vec3(-1.433277f, 0.0f, -27.45f));
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelPuertaDer));
        PuertaDer.Draw(lightingShader);

        // Puerta izquierda (bisagra lateral izquierda, abre hacia dentro)
        glm::mat4 modelPuertaIzq = glm::mat4(1.0f);
        modelPuertaIzq = glm::translate(modelPuertaIzq, glm::vec3(-1.326733f, 0.0f, 27.45f));
        modelPuertaIzq = glm::rotate(modelPuertaIzq, glm::radians(rotPuerta), glm::vec3(0.0f, 1.0f, 0.0f));
        modelPuertaIzq = glm::translate(modelPuertaIzq, glm::vec3(1.326733f, 0.0f, -27.45f));
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelPuertaIzq));
        PuertaIzq.Draw(lightingShader);


		// --- Dibuja el skybox ---
        glDepthFunc(GL_LEQUAL);
        skyboxShader.Use();
        view = glm::mat4(glm::mat3(camera.GetViewMatrix()));
        glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glBindVertexArray(skyboxVAO);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}

// Movimiento de cámara y luz
void DoMovement()
{
    if (keys[GLFW_KEY_W] || keys[GLFW_KEY_UP])    camera.ProcessKeyboard(FORWARD, deltaTime);
    if (keys[GLFW_KEY_S] || keys[GLFW_KEY_DOWN])  camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (keys[GLFW_KEY_A] || keys[GLFW_KEY_LEFT])  camera.ProcessKeyboard(LEFT, deltaTime);
    if (keys[GLFW_KEY_D] || keys[GLFW_KEY_RIGHT]) camera.ProcessKeyboard(RIGHT, deltaTime);

    // Mover luz puntual
    if (keys[GLFW_KEY_L]) pointLightPositions[0].x += 0.01f;
    if (keys[GLFW_KEY_J]) pointLightPositions[0].x -= 0.01f;
    if (keys[GLFW_KEY_I]) pointLightPositions[0].y += 0.01f;
    if (keys[GLFW_KEY_K]) pointLightPositions[0].y -= 0.01f;
    if (keys[GLFW_KEY_U]) pointLightPositions[0].z -= 0.01f;
    if (keys[GLFW_KEY_O]) pointLightPositions[0].z += 0.01f;
}

// Teclado
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
    if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
        glfwSetWindowShouldClose(window, GL_TRUE);

    if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS)   keys[key] = true;
        else if (action == GLFW_RELEASE) keys[key] = false;
    }

	// Animación puerta
    if (key == GLFW_KEY_K && action == GLFW_PRESS)
    {
        puertaAbierta = !puertaAbierta; // Alterna estado
    }
}

void Animation() {
    if (puertaAbierta) {
        if (rotPuerta < 90.0f)  // Ángulo máximo de apertura
            rotPuerta += velocidadPuerta;
    }
    else {
        if (rotPuerta > 0.0f)   // Cierra
            rotPuerta -= velocidadPuerta;
    }
}

// Mouse
void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
    if (firstMouse)
    {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }

    GLfloat xOffset = xPos - lastX;
    GLfloat yOffset = lastY - yPos;
    lastX = xPos;
    lastY = yPos;

    camera.ProcessMouseMovement(xOffset, yOffset);
}

// --- Función para crear VAO, VBO y EBO ---
void CrearObjeto(GLuint& VAO, GLuint& VBO, GLuint& EBO, GLfloat* vertices, GLuint* indices, int tamV, int tamI)
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, tamV, vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, tamI, indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(GLfloat), (GLvoid*)(5 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
}

void CrearObjetoSkyBox(GLuint& VAO, GLuint& VBO, GLuint& EBO, GLfloat* vertices, GLuint* indices, int tamV, int tamI)
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, tamV, vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, tamI, indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

// --- Función para cargar texturas ---
GLuint CargarTextura(const char* ruta)
{
    GLuint texturaID;
    glGenTextures(1, &texturaID);
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(ruta, &width, &height, &nrChannels, STBI_rgb_alpha);

    if (data)
    {
        glBindTexture(GL_TEXTURE_2D, texturaID);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }
    else
    {
        std::cout << "Error al cargar textura: " << ruta << std::endl;
    }
    stbi_image_free(data);
    return texturaID;
}

void DibujarBarda(glm::vec3 posicion, float rotacionY, Shader& shader, GLuint VAO, GLuint textura, GLint modelLoc)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, posicion);
    model = glm::rotate(model, glm::radians(rotacionY), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(1.0f, 2.0f, 1.0f)); 
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textura);
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}