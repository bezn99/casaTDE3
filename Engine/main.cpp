#include <fstream>
#include <iostream>
#include <math.h>
#include "CSceneManager.h"

// Inclusões do OpenGL Legacy nativo do Windows
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>

// Biblioteca para carregar imagens (já presente no seu projeto)
#include "stb_image.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

#define PI 3.14159265358979323846f

// Timing e Câmara Livre
float deltaTime = 0.0f, lastFrame = 0.0f;
float camX = 0.0f, camY = 3.0f, camZ = 16.0f;
float yaw = -90.0f, pitch = 0.0f;
float lastMouseX = 400.0f, lastMouseY = 300.0f;
bool firstMouse = true;

// IDs das Texturas
GLuint texCasaAtlas, texCaixa, texChao;

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}
void PrintOpenGLInfo() {}

// ===== FUNÇÕES DE TEXTURA =====

GLuint CarregaTextura(const char* caminho) {
    GLuint textureID = 0;
    int width, height, nrChannels;

    // Inverte a imagem verticalmente
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(caminho, &width, &height, &nrChannels, 0);

    if (data) {
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

        stbi_image_free(data);
    }
    else {
        std::cout << "AVISO: Falha ao carregar textura: " << caminho << std::endl;
    }
    return textureID;
}

void CarregaTodasAsTexturas() {
    // Nomes baseados no print que enviou
    texCasaAtlas = CarregaTextura("CasaAtlas.jpg");
    texCaixa = CarregaTextura("CRATE.bmp");
    texChao = CarregaTextura("grama.bmp");
}

// ===== FUNÇÕES DO EXERCÍCIO 3 =====

// Desenha a estrutura da casa usando UV Mapping para extrair cada parte do CasaAtlas.jpg
void DesenhaCasaCorpo() {
    glBegin(GL_QUADS);
    // Face Frontal (Dividida em Janela, Porta e Madeira Lisa)
    glNormal3f(0.0f, 0.0f, 1.0f);
    // 1. Esquerda (Janela - Canto inferior direito do Atlas)
    glTexCoord2f(0.5f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.166f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.5f); glVertex3f(-0.166f, 0.5f, 0.5f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(-0.5f, 0.5f, 0.5f);

    // 2. Centro (Porta - Canto superior esquerdo do Atlas)
    glTexCoord2f(0.0f, 0.5f); glVertex3f(-0.166f, -0.5f, 0.5f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(0.166f, -0.5f, 0.5f);
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.166f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.166f, 0.5f, 0.5f);

    // 3. Direita (Madeira Lisa - Canto inferior esquerdo do Atlas)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.166f, -0.5f, 0.5f);
    glTexCoord2f(0.5f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 0.5f); glVertex3f(0.166f, 0.5f, 0.5f);

    // Face Traseira (Madeira Lisa esticada)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.5f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 0.5f); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -0.5f, -0.5f);

    // Face Esquerda (Madeira Lisa)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(0.5f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 0.5f); glVertex3f(-0.5f, 0.5f, -0.5f);

    // Face Direita (Madeira Lisa)
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(0.5f, 0.0f); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 0.5f); glVertex3f(0.5f, 0.5f, 0.5f);
    glEnd();
}

// Desenha o Telhado recortando a textura do canto superior direito do Atlas
void DesenhaTelhado() {
    glBegin(GL_TRIANGLES);
    // Frente
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.5f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(0.75f, 1.0f); glVertex3f(0.0f, 0.5f, 0.5f);
    // Trás
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 0.5f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(0.75f, 1.0f); glVertex3f(0.0f, 0.5f, -0.5f);
    glEnd();

    glBegin(GL_QUADS);
    // Queda Esquerda
    glNormal3f(-0.7f, 0.7f, 0.0f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 0.5f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, 0.5f, 0.5f);
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, 0.5f, -0.5f);
    // Queda Direita
    glNormal3f(0.7f, 0.7f, 0.0f);
    glTexCoord2f(0.5f, 0.5f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.5f); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, 0.5f, -0.5f);
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, 0.5f, 0.5f);
    glEnd();
}

// Desenha um cubo simples e texturiza todas as faces por inteiro (0 a 1)
void DesenhaCuboGenerico() {
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f); // Frente
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f, 0.5f, 0.5f);

    glNormal3f(0.0f, 0.0f, -1.0f); // Trás
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -0.5f, -0.5f);

    glNormal3f(-1.0f, 0.0f, 0.0f); // Esquerda
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f, 0.5f, -0.5f);

    glNormal3f(1.0f, 0.0f, 0.0f); // Direita
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(0.5f, 0.5f, 0.5f);

    glNormal3f(0.0f, 1.0f, 0.0f); // Topo
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glEnd();
}

void DesenhaCena() {
    glColor3f(1.0f, 1.0f, 1.0f); // Branco limpo para a luz não alterar a cor da textura

    // === CHÃO DE GRAMA ===
    glBindTexture(GL_TEXTURE_2D, texChao);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    // Multiplicado por 20 para fazer a grama repetir-se em vez de ficar gigante e borrada
    glTexCoord2f(0.0f, 20.0f); glVertex3f(-25.0f, 0.0f, -25.0f);
    glTexCoord2f(0.0f, 0.0f);  glVertex3f(-25.0f, 0.0f, 25.0f);
    glTexCoord2f(20.0f, 0.0f); glVertex3f(25.0f, 0.0f, 25.0f);
    glTexCoord2f(20.0f, 20.0f); glVertex3f(25.0f, 0.0f, -25.0f);
    glEnd();

    // === CASA ===
    glBindTexture(GL_TEXTURE_2D, texCasaAtlas);

    // 1. Corpo da Casa
    glPushMatrix();
    glTranslatef(-2.0f, 2.0f, 0.0f);
    glScalef(10.0f, 4.0f, 5.0f);
    DesenhaCasaCorpo();
    glPopMatrix();

    // 2. Telhado
    glPushMatrix();
    glTranslatef(-2.0f, 5.2f, 0.0f);
    glScalef(11.0f, 2.4f, 5.5f); // Telhado um pouco maior para criar beirais
    DesenhaTelhado();
    glPopMatrix();

    // === CAIXAS (CRATES) ===
    glBindTexture(GL_TEXTURE_2D, texCaixa);

    // Caixa Grande
    glPushMatrix();
    glTranslatef(5.5f, 1.5f, 1.0f);
    glScalef(3.0f, 3.0f, 3.0f);
    DesenhaCuboGenerico();
    glPopMatrix();

    // Caixa Média
    glPushMatrix();
    glTranslatef(4.5f, 1.0f, 3.5f);
    glScalef(2.0f, 2.0f, 2.0f);
    DesenhaCuboGenerico();
    glPopMatrix();

    // Caixa Pequena
    glPushMatrix();
    glTranslatef(6.5f, 0.5f, 3.5f);
    glScalef(1.0f, 1.0f, 1.0f);
    DesenhaCuboGenerico();
    glPopMatrix();
}
// ===============================================

int main()
{
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(primary);
    int monitorX, monitorY;
    glfwGetMonitorPos(primary, &monitorX, &monitorY);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Exercicio 3 - Casa Texturizada", NULL, NULL);
    if (window == NULL) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwSetWindowPos(window, monitorX + (mode->width - SCR_WIDTH) / 2, monitorY + (mode->height - SCR_HEIGHT) / 2);
    glfwShowWindow(window);

    InputManager& input = InputManager::GetInstance();
    input.Initialize(window);
    input.SetCursorMode(GLFW_CURSOR_DISABLED);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) return -1;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // Activa as texturas no OpenGL
    glEnable(GL_TEXTURE_2D);

    // Chama a função para carregar as imagens na memória da placa gráfica
    CarregaTodasAsTexturas();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();

    CSceneManager* pSceneManager = new CSceneManager();

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // ===== CÂMARA LIVRE (Look & Movimento) =====
        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);

        if (firstMouse) { lastMouseX = (float)mouseX; lastMouseY = (float)mouseY; firstMouse = false; }

        yaw += ((float)mouseX - lastMouseX) * 0.1f;
        pitch += (lastMouseY - (float)mouseY) * 0.1f;
        lastMouseX = (float)mouseX; lastMouseY = (float)mouseY;

        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        float dirX = cos(yaw * PI / 180.0f) * cos(pitch * PI / 180.0f);
        float dirY = sin(pitch * PI / 180.0f);
        float dirZ = sin(yaw * PI / 180.0f) * cos(pitch * PI / 180.0f);

        float rightX = -dirZ, rightZ = dirX;
        float length = sqrt(rightX * rightX + rightZ * rightZ);
        if (length > 0) { rightX /= length; rightZ /= length; }

        float velocity = 15.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { camX += dirX * velocity; camY += dirY * velocity; camZ += dirZ * velocity; }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { camX -= dirX * velocity; camY -= dirY * velocity; camZ -= dirZ * velocity; }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { camX -= rightX * velocity; camZ -= rightZ * velocity; }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { camX += rightX * velocity; camZ += rightZ * velocity; }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) camY += velocity;
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) camY -= velocity;
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);

        // ===== RENDERIZAÇÃO DA CENA =====
        glClearColor(0.5f, 0.7f, 1.0f, 1.0f); // Fundo azul claro para simular o céu diurno
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(0);

        GLfloat lightPos[] = { 10.0f, 20.0f, 15.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, (double)SCR_WIDTH / (double)SCR_HEIGHT, 0.1, 100.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(camX, camY, camZ, camX + dirX, camY + dirY, camZ + dirZ, 0.0, 1.0, 0.0);

        DesenhaCena();

        input.Update();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    if (pSceneManager) delete pSceneManager;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
    return 0;
}