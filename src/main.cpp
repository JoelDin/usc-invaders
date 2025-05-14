/***********************************************************
 *  Proyecto:  Juego de USC Invaders
 *  Autores:   Joel Míguez Castelo, Diego Nores García
 *  Fecha:     2025
 *  Descripcion: Juego de Espace Invaders en OpenGL 3.3
 ***********************************************************/

#include "glad.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "dibujar.h"
#include "lecturaShader_0_9.h"
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

#if defined(__linux__)
#include <unistd.h>
#endif


// Librerias para cargar archivos OBJ a un vao
#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h" //esta en los includes

// Libreria para añadir texturas
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" //necesario descargar la libreria  

// ==================Definiciones =================
unsigned int SCR_WIDTH; 
unsigned int SCR_HEIGHT;
#define ARADIANES 0.0174f

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

// Directorio donde esta el ejecutable. CMake copia ahi las carpetas shaders/ y
// assets/, asi que todas las rutas se resuelven a partir de el y el juego se
// puede lanzar desde cualquier directorio.
std::string directorioBase = "./";

std::string obtenerDirectorioEjecutable(const char* argv0){

    std::string rutaEjecutable;
#if defined(__linux__)
    char buffer[4096];
    ssize_t longitud = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (longitud > 0){
        buffer[longitud] = '\0';
        rutaEjecutable = buffer;
    }
#endif
    if (rutaEjecutable.empty() && argv0 != NULL)
        rutaEjecutable = argv0;

    size_t pos = rutaEjecutable.find_last_of("/\\");
    if (pos == std::string::npos)
        return "./";
    return rutaEjecutable.substr(0, pos + 1);
}

// Devuelve la ruta completa de un recurso (shader, textura, modelo...)
std::string ruta(const std::string& relativa){
    return directorioBase + relativa;
}

// Variables Globales
bool gameOver = false;
bool GAMEOVER = false;
bool inicio = true;
bool WIN = false;
bool fin = true;
bool win = false;
bool fps = false;
float cameraAngle = 90.0f;       // Ángulo para primera/tercera persona
int cameraMode = 0;              // 0 = isométrica, 1 = 1ª persona, 2 = 3ª persona
bool acelerar = false; 
GLfloat anglewheel = 0.0f;
double lastTime = glfwGetTime(), currentTime, deltaTime;
int nbtrames = 0;
int selectedObject = 0;
float orthoSize = 30.0f;

int modo_movimiento = 0; // 0 = recto, 1 = con giros

float aspectRatio;

// Shader
GLuint shaderProgram, skyboxShaderProgram;
GLuint disparo, disparo1, gameOverTextura, winTextura, inicioTextura;

unsigned int skyboxVAO, skyboxVBO;

float skyboxVertices[] = {
    // posicions       
    -100.0f,  100.0f, -100.0f,
    -100.0f, -100.0f, -100.0f,
     100.0f, -100.0f, -100.0f,
     100.0f, -100.0f, -100.0f,
     100.0f,  100.0f, -100.0f,
    -100.0f,  100.0f, -100.0f,

    -100.0f, -100.0f,  100.0f,
    -100.0f, -100.0f, -100.0f,
    -100.0f,  100.0f, -100.0f,
    -100.0f,  100.0f, -100.0f,
    -100.0f,  100.0f,  100.0f,
    -100.0f, -100.0f,  100.0f,

     100.0f, -100.0f, -100.0f,
     100.0f, -100.0f,  100.0f,
     100.0f,  100.0f,  100.0f,
     100.0f,  100.0f,  100.0f,
     100.0f,  100.0f, -100.0f,
     100.0f, -100.0f, -100.0f,

    -100.0f, -100.0f,  100.0f,
    -100.0f,  100.0f,  100.0f,
     100.0f,  100.0f,  100.0f,
     100.0f,  100.0f,  100.0f,
     100.0f, -100.0f,  100.0f,
    -100.0f, -100.0f,  100.0f,

    -100.0f,  100.0f, -100.0f,
     100.0f,  100.0f, -100.0f,
     100.0f,  100.0f,  100.0f,
     100.0f,  100.0f,  100.0f,
    -100.0f,  100.0f,  100.0f,
    -100.0f,  100.0f, -100.0f,

    -100.0f, -100.0f, -100.0f,
    -100.0f, -100.0f,  100.0f,
     100.0f, -100.0f, -100.0f,
     100.0f, -100.0f, -100.0f,
    -100.0f, -100.0f,  100.0f,
     100.0f, -100.0f,  100.0f
};

float vertices_cubo1[] = {
    // posiciones        // normales        // UVs
    // cara frontal
    -1.0f, -1.0f,  1.0f,  0, 0, 1,  0.0f, 0.0f,
     1.0f, -1.0f,  1.0f,  0, 0, 1,  1.0f, 0.0f,
     1.0f,  1.0f,  1.0f,  0, 0, 1,  1.0f, 1.0f,
     1.0f,  1.0f,  1.0f,  0, 0, 1,  1.0f, 1.0f,
    -1.0f,  1.0f,  1.0f,  0, 0, 1,  0.0f, 1.0f,
    -1.0f, -1.0f,  1.0f,  0, 0, 1,  0.0f, 0.0f,

    // cara trasera
    -1.0f, -1.0f, -1.0f,  0, 0, -1,  1.0f, 0.0f,
    -1.0f,  1.0f, -1.0f,  0, 0, -1,  1.0f, 1.0f,
     1.0f,  1.0f, -1.0f,  0, 0, -1,  0.0f, 1.0f,
     1.0f,  1.0f, -1.0f,  0, 0, -1,  0.0f, 1.0f,
     1.0f, -1.0f, -1.0f,  0, 0, -1,  0.0f, 0.0f,
    -1.0f, -1.0f, -1.0f,  0, 0, -1,  1.0f, 0.0f,

    // cara izquierda
    -1.0f,  1.0f,  1.0f,  -1, 0, 0,  1.0f, 0.0f,
    -1.0f,  1.0f, -1.0f,  -1, 0, 0,  1.0f, 1.0f,
    -1.0f, -1.0f, -1.0f,  -1, 0, 0,  0.0f, 1.0f,
    -1.0f, -1.0f, -1.0f,  -1, 0, 0,  0.0f, 1.0f,
    -1.0f, -1.0f,  1.0f,  -1, 0, 0,  0.0f, 0.0f,
    -1.0f,  1.0f,  1.0f,  -1, 0, 0,  1.0f, 0.0f,

    // cara derecha
     1.0f,  1.0f,  1.0f,   1, 0, 0,  1.0f, 0.0f,
     1.0f, -1.0f, -1.0f,   1, 0, 0,  0.0f, 1.0f,
     1.0f,  1.0f, -1.0f,   1, 0, 0,  1.0f, 1.0f,
     1.0f, -1.0f, -1.0f,   1, 0, 0,  0.0f, 1.0f,
     1.0f,  1.0f,  1.0f,   1, 0, 0,  1.0f, 0.0f,
     1.0f, -1.0f,  1.0f,   1, 0, 0,  0.0f, 0.0f,

    // cara inferior
    -1.0f, -1.0f, -1.0f,   0, -1, 0,  0.0f, 1.0f,
     1.0f, -1.0f, -1.0f,   0, -1, 0,  1.0f, 1.0f,
     1.0f, -1.0f,  1.0f,   0, -1, 0,  1.0f, 0.0f,
     1.0f, -1.0f,  1.0f,   0, -1, 0,  1.0f, 0.0f,
    -1.0f, -1.0f,  1.0f,   0, -1, 0,  0.0f, 0.0f,
    -1.0f, -1.0f, -1.0f,   0, -1, 0,  0.0f, 1.0f,

    // cara superior
    -1.0f,  1.0f, -1.0f,   0, 1, 0,  0.0f, 1.0f,
    -1.0f,  1.0f,  1.0f,   0, 1, 0,  0.0f, 0.0f,
     1.0f,  1.0f,  1.0f,   0, 1, 0,  1.0f, 0.0f,
     1.0f,  1.0f,  1.0f,   0, 1, 0,  1.0f, 0.0f,
     1.0f,  1.0f, -1.0f,   0, 1, 0,  1.0f, 1.0f,
    -1.0f,  1.0f, -1.0f,   0, 1, 0,  0.0f, 1.0f,
};

// VAO globales para distintas geometrías
unsigned int VAO;             // Ejes
unsigned int VAOCubo;         // Cubo (se usa para vehículo, ruedas, etc.)

// VAOs y buffers para el modelo OBJ que es el circuito de mario kart
// SACADO DE BLENDER
GLuint VAO_obj;
GLuint VBO_obj;
GLuint EBO_obj;
std::vector<float> vertices_obj;            // Vértices: cada vértice tiene 9 floats: 3 posición, 3 color, 3 normal
std::vector<unsigned int> indices_obj;      // Índices del OBJ porque asi se define un obj

// Variables para cambiar la dificultad
float tiempoEntreDisparos;
float intervaloDisparos;
int num_enemigos;
float velocidadEnemigos;
float velocidadNave;
float tamañoEnemigos;
int enimgos_restantes;

// Configuramos las variables dependiendo de la dificultad
void inicializarDificultad(int num){

    if (num == 1){
        num_enemigos = 4;
        velocidadEnemigos = 0.2f;
        velocidadNave = -30.0f;
        intervaloDisparos = 2.0f;
        tiempoEntreDisparos = 0.1f;
        tamañoEnemigos = 6.0f;
        enimgos_restantes = 4;
    } else if (num == 2){
        num_enemigos = 6;
        velocidadEnemigos = 0.4f;
        velocidadNave = -20.0f;
        intervaloDisparos = 1.0f;
        tiempoEntreDisparos = 0.3f;
        tamañoEnemigos = 5.0f;
        enimgos_restantes = 6;
    } else if (num == 3){
        num_enemigos = 8;
        velocidadEnemigos = 0.6f;
        velocidadNave = -7.0f;
        intervaloDisparos = 0.5f;
        tiempoEntreDisparos = 0.4f;
        tamañoEnemigos = 3.0f;
        enimgos_restantes = 8;
    }
}

// Variables de la hitbox
struct Hitbox{
    glm::vec3 min;
    glm::vec3 max;
};

// Función para calcular la colisión entre dos hitboxes AABB
bool colisionAABB(const Hitbox& a, const Hitbox& b) {
    return (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
           (a.min.y <= b.max.y && a.max.y >= b.min.y) &&
           (a.min.z <= b.max.z && a.max.z >= b.min.z);
}

// Función para calcular la hitbox de un objeto
Hitbox calcularHitbox(const glm::vec3& posicion, const glm::vec3& escala) {
    glm::vec3 halfSize = escala * 0.5f;
    return {
        posicion - halfSize,
        posicion + halfSize
    };
}

// Estructura para almacenar las texturas de los materiales
struct MaterialTexturas {
    GLuint diffuse = 0;
    GLuint specular = 0;
    GLuint emissive = 0;
    GLuint bump = 0;
};

// Estructura para almacenar los objetos de blender
struct Obj {
    GLuint VAO;
    GLuint VBO;
    GLuint EBO;
    std::vector<float> vertices;           // Vértices: cada vértice tiene 11 floats: 3 posición, 3 color, 3 normal, 2 UV
    std::vector<unsigned int> indices;     // Índices del OBJ porque así se define un OBJ
    std::vector<MaterialTexturas> texturasMateriales; // Añade esto    
    int mat_id = 0;  // <= esto es nuevo
};

// Declaración de objetos
Obj suelo;
Obj nave;
Obj invader;
Obj invader1;
Obj invader2;
Obj invader3;

// Estructura para enemigos
struct Enemigo{

    glm::vec3 posicion;
    float velocidad;
    float escala;
    bool activo;
    Obj *objeto; // Objeto asociado al enemigofloat 
    float tiempoUltimoDisparo; 
};

// Declaración de enemigos
Enemigo enemigos[9];

// Inicializamos los enemigos
void inicializarEnemigos(){
    if (num_enemigos == 4){
        enemigos[0] = { glm::vec3(10.0f, 1.0f, -10.0f), velocidadEnemigos, tamañoEnemigos, true, &invader, 0.0f };
        enemigos[1] = { glm::vec3(50.0f, 1.0f, -50.0f), velocidadEnemigos, tamañoEnemigos, true, &invader1, 0.0f };
        enemigos[2] = { glm::vec3(20.0f, 1.0f, -20.0f), velocidadEnemigos, tamañoEnemigos, true, &invader2, 0.0f };
        enemigos[3] = { glm::vec3(40.0f, 1.0f, -40.0f), velocidadEnemigos, tamañoEnemigos, true, &invader3, 0.0f };
    } else if (num_enemigos == 6){
        enemigos[0] = { glm::vec3(10.0f, 1.0f, -10.0f), velocidadEnemigos, tamañoEnemigos, true, &invader, 0.0f };
        enemigos[1] = { glm::vec3(50.0f, 1.0f, -50.0f), velocidadEnemigos, tamañoEnemigos, true, &invader1, 0.0f };
        enemigos[2] = { glm::vec3(20.0f, 1.0f, -20.0f), velocidadEnemigos, tamañoEnemigos, true, &invader2, 0.0f };
        enemigos[3] = { glm::vec3(40.0f, 1.0f, -40.0f), velocidadEnemigos, tamañoEnemigos, true, &invader3, 0.0f };
        enemigos[4] = { glm::vec3(30.0f, 1.0f, -30.0f), velocidadEnemigos, tamañoEnemigos, true, &invader, 0.0f };
        enemigos[5] = { glm::vec3(0.0f, 1.0f, -15.0f), velocidadEnemigos, tamañoEnemigos, true, &invader1, 0.0f };
    } else if (num_enemigos == 8){
        enemigos[0] = { glm::vec3(10.0f, 1.0f, -10.0f), velocidadEnemigos, tamañoEnemigos, true, &invader, 0.0f };
        enemigos[1] = { glm::vec3(50.0f, 1.0f, -50.0f), velocidadEnemigos, tamañoEnemigos, true, &invader1, 0.0f };
        enemigos[2] = { glm::vec3(20.0f, 1.0f, -20.0f), velocidadEnemigos, tamañoEnemigos, true, &invader2, 0.0f };
        enemigos[3] = { glm::vec3(40.0f, 1.0f, -40.0f), velocidadEnemigos, tamañoEnemigos, true, &invader3, 0.0f };
        enemigos[4] = { glm::vec3(30.0f, 1.0f, -30.0f), velocidadEnemigos, tamañoEnemigos, true, &invader, 0.0f };
        enemigos[5] = { glm::vec3(0.0f, 1.0f, -15.0f), velocidadEnemigos, tamañoEnemigos, true, &invader1, 0.0f };
        enemigos[6] = { glm::vec3(25.0f, 1.0f, -45.0f), velocidadEnemigos, tamañoEnemigos, true, &invader2, 0.0f };
        enemigos[7] = { glm::vec3(15.0f, 1.0f, -25.0f), velocidadEnemigos, tamañoEnemigos, true, &invader3, 0.0f };
    }
}

// Estructura para Objetos
struct Objeto {
    float px, py, pz;           // Posición
    float angulo_trans;         // Rotación (grados)
    float velocidad;            // Velocidad de movimiento
    float sx, sy, sz;           // Escala
    GLuint VAO;                 // VAO para renderizar el objeto
};

// Inicializamos los objetos 
Objeto base         = {0, 1.0f, 50.0f,    0, 0, 10, 2, 4.0f, 0};
Objeto cabina       = {5.0f, 1.0f, 0,      0, 0, 2.0f, 3.0f, 4.0f, 0};
Objeto articulacion = {-0.4f, 0.4f, 0,    35, 0, 1.0f, 1.0f, 1.0f, 0};
Objeto brazo        = {0.0f, 3.0f, 0,      0, 0, 0.5f, 6.0f, 0.5f, 0};

// Funcion para cargar texturas
GLuint cargarTextura(const std::string& ruta){

    GLuint textura = 0;
    glGenTextures(1, &textura);
    glBindTexture(GL_TEXTURE_2D, textura);

    int width, height, channels;
    unsigned char* data = stbi_load(ruta.c_str(), &width, &height, &channels, 0);

    if (data) {
        GLenum formato = (channels == 4) ? GL_RGBA : (channels == 1 ? GL_RED : GL_RGB);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, formato, width, height, 0, formato, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
    } else {
        std::cerr << "Error al cargar la textura: " << ruta << std::endl;
    }

    return textura;
}

// ================== Función para cargar el OBJ ==================
bool cargarObj(const std::string& archivo, Obj &obj){

    const std::string directorioModelos = ruta("assets/models/");

    tinyobj::attrib_t atributos;
    std::vector<tinyobj::shape_t> formas;
    std::vector<tinyobj::material_t> materiales;
    std::string error, warning;

    bool exito = tinyobj::LoadObj(&atributos, &formas, &materiales, &warning, &error,
                                  archivo.c_str(), directorioModelos.c_str(), true);
    if (!exito){
        std::cerr << "Error al cargar el archivo OBJ: " << error << std::endl;
        return false;
    }

    obj.vertices.clear();
    obj.indices.clear();

    std::vector<MaterialTexturas> texturasMateriales(materiales.size());

    for (size_t i = 0; i < materiales.size(); ++i) {
        if (!materiales[i].diffuse_texname.empty()) {
            std::string rutaTextura = directorioModelos + materiales[i].diffuse_texname;
            texturasMateriales[i].diffuse = cargarTextura(rutaTextura);
            // Las texturas de MagicaVoxel son paletas de 256x1: sin filtrado
            glBindTexture(GL_TEXTURE_2D, texturasMateriales[i].diffuse);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        }

    }

   
    for (size_t s = 0; s < formas.size(); s++) {
        size_t index_offset = 0;

        for (size_t f = 0; f < formas[s].mesh.num_face_vertices.size(); f++) {
            int fv = formas[s].mesh.num_face_vertices[f];
            int mat_id = formas[s].mesh.material_ids[f];

            // Solo asignar mat_id al inicio, si aún no se ha definido
            if (obj.indices.empty()) {
                obj.mat_id = mat_id;
            }

            for (size_t v = 0; v < fv; v++) {
                tinyobj::index_t idx = formas[s].mesh.indices[index_offset + v];

                float vx = atributos.vertices[3 * idx.vertex_index + 0];
                float vy = atributos.vertices[3 * idx.vertex_index + 1];
                float vz = atributos.vertices[3 * idx.vertex_index + 2];
                obj.vertices.push_back(vx);
                obj.vertices.push_back(vy);
                obj.vertices.push_back(vz);

                obj.vertices.push_back(materiales[mat_id].diffuse[0]);
                obj.vertices.push_back(materiales[mat_id].diffuse[1]);
                obj.vertices.push_back(materiales[mat_id].diffuse[2]);

                if (idx.normal_index >= 0 && !atributos.normals.empty()) {
                    float nx = atributos.normals[3 * idx.normal_index + 0];
                    float ny = atributos.normals[3 * idx.normal_index + 1];
                    float nz = atributos.normals[3 * idx.normal_index + 2];
                    obj.vertices.push_back(nx);
                    obj.vertices.push_back(ny);
                    obj.vertices.push_back(nz);
                } else {
                    obj.vertices.push_back(0.0f);
                    obj.vertices.push_back(1.0f);
                    obj.vertices.push_back(0.0f);
                }

                // Coordenadas de textura (indican el color de la paleta)
                if (idx.texcoord_index >= 0 && !atributos.texcoords.empty()) {
                    obj.vertices.push_back(atributos.texcoords[2 * idx.texcoord_index + 0]);
                    obj.vertices.push_back(atributos.texcoords[2 * idx.texcoord_index + 1]);
                } else {
                    obj.vertices.push_back(0.0f);
                    obj.vertices.push_back(0.0f);
                }

                obj.indices.push_back(obj.indices.size());
            }
            index_offset += fv;
        }
    }


    obj.texturasMateriales = texturasMateriales;

    if (!warning.empty()){
        std::cout << "Warning al cargar OBJ: " << warning << std::endl;
    }

    return true;
}

// ================== Función para inicializar buffers del OBJ ==================
void inicializarBuffersObj(Obj &obj){
   
    //ahora que ya lo tenemos como un array de vertices e indices ya podemos hacerle el VAO
    glGenVertexArrays(1, &obj.VAO);
    glBindVertexArray(obj.VAO);

    glGenBuffers(1, &obj.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, obj.VBO);
    glBufferData(GL_ARRAY_BUFFER, obj.vertices.size() * sizeof(float), obj.vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &obj.EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, obj.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, obj.indices.size() * sizeof(unsigned int), obj.indices.data(), GL_STATIC_DRAW);

    // Cada vértice: 3 posición, 3 color, 3 normal, 2 UV
    const GLsizei stride = 11 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(9 * sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
}

// DIBUJA OBJETOS QUE NO SON OBJ es decir sin usar MTL
void dibujarObjeto(GLuint shader, GLuint VAO, int numVertices, const glm::mat4 &transform, const glm::vec3 &color){

    GLuint useTextureLocation = glGetUniformLocation(shader, "useTexture");
    glUniform1i(useTextureLocation, 0);  // 1 para usar la textura

    int transformLoc = glGetUniformLocation(shader, "model");
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

    // Desactivar la iluminación
    GLuint useLuzLocation = glGetUniformLocation(shader, "noLuz");
    glUniform1i(useLuzLocation, 0);  // 0 para desactivar la luz

    // Para objetos normales se usa el color uniforme
    glUniform3fv(glGetUniformLocation(shader, "Color"), 1, glm::value_ptr(color));

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, numVertices);
}

// Pinta objetos que tienen textura
void pintarDisparos(GLuint shader, GLuint VAO, int numVertices, const glm::mat4 &transform, GLuint textura){

    glUseProgram(shader);

    // Enviar la matriz de transformación al shader
    int transformLoc = glGetUniformLocation(shader, "model");
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

    // Desactivar la iluminación
    GLuint useLuzLocation = glGetUniformLocation(shader, "noLuz");
    glUniform1i(useLuzLocation, 1);  // 1 para activar la luz

    // Habilitar el uso de texturas
    GLuint useTextureLocation = glGetUniformLocation(shader, "useTexture");
    glUniform1i(useTextureLocation, 1);  // 1 para usar la textura

    // Vincular la textura
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textura);
    glUniform1i(glGetUniformLocation(shader, "diffuseTexture"), 0);

    // Dibujar el objeto
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, numVertices);
    glBindVertexArray(0);

    // Desvincular la textura
    glBindTexture(GL_TEXTURE_2D, 0);
}

// Dibuja objetos que tienen textura y son OBJ
void dibujarObjetoOBJ(GLuint shader, GLuint VAO, int numIndices, const glm::mat4 &transform, const Obj& ob) {

    // Enviar matriz de transformación al shader
    GLint transformLoc = glGetUniformLocation(shader, "model");
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

    // Desactivar la iluminación
    GLuint useLuzLocation = glGetUniformLocation(shader, "noLuz");
    glUniform1i(useLuzLocation, 0);  // 0 para desactivar la luz

    // Obtener el material ID del objeto
    int mat_id = ob.mat_id;

    if (mat_id < 0 || mat_id >= ob.texturasMateriales.size()) {
        std::cerr << "mat_id inválido en dibujarObjetoOBJ: " << mat_id << std::endl;
        return;
    }
    // Obtener las texturas del material
    const MaterialTexturas& matTex = ob.texturasMateriales[mat_id];
    GLuint useTextureLocation = glGetUniformLocation(shader, "useTexture");
    glUniform1i(useTextureLocation, 1);  // 1 para usar la textura
    bool tieneTextura = false;

    // Textura difusa
    if (matTex.diffuse != 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, matTex.diffuse);
        glUniform1i(glGetUniformLocation(shader, "diffuseTexture"), 0);
        tieneTextura = true;
    }


    // Dibujar
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, numIndices, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    // Limpiar binding de texturas
    for (int i = 0; i <= 3; ++i) {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}

// Cargar la textura del cubo map
unsigned int loadCubemap(vector<std::string> faces){

    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrChannels;
    for (unsigned int i = 0; i < faces.size(); i++)
    {
        unsigned char *data = stbi_load(ruta(faces[i]).c_str(), &width, &height, &nrChannels, 0);
        if (data)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 
                         0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data
            );
            stbi_image_free(data);
            //std::cout << "Numero de canales: " << nrChannels << std::endl;

        }
        else
        {
            std::cout << "Cubemap tex failed to load at path: " << ruta(faces[i]) << std::endl;
            stbi_image_free(data);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}

// Nombres de las texturas del cube map
vector<std::string> faces= {
    "assets/textures/right.jpg",
    "assets/textures/left.jpg",
    "assets/textures/top.jpg",
    "assets/textures/bottom.jpg",
    "assets/textures/front.jpg",
    "assets/textures/back.jpg"
};

// Variable del cubemap
unsigned int cubemapTexture; 

// Configuración de la cámara según el modo seleccionado
void configurarCamara(GLuint shader){

    glm::mat4 projection, view;
    int projectionLoc = glGetUniformLocation(shader, "projection");
    int viewLoc = glGetUniformLocation(shader, "view");

    if (cameraMode == 1){  // Primera persona

        projection = glm::perspective(glm::radians(45.0f), float(SCR_WIDTH) / SCR_HEIGHT, 1.0f, 500.0f);
        float distancia = 0.0f, altura = 1.0f;
        glm::vec3 eye(
            base.px + distancia * cos(cameraAngle * ARADIANES),
            base.py + altura ,
            base.pz + distancia * sin(cameraAngle * ARADIANES)
        );
        glm::vec3 center(
            base.px + 100.0f * cos((cameraAngle + 180.0f) * ARADIANES),
            base.py + altura,
            base.pz + 100.0f * sin((cameraAngle + 180.0f) * ARADIANES)
        );        
       view = glm::lookAt(eye, center, glm::vec3(0,1,0));
    }

    else if (cameraMode == 2){ // tercera persona
            projection = glm::perspective(glm::radians(45.0f), float(SCR_WIDTH) / SCR_HEIGHT, 1.0f, 500.0f);
            float distancia = 3.0f, altura = 1.5f;
            glm::vec3 eye(
                base.px + distancia * cos(cameraAngle * ARADIANES),
                base.py + altura ,
                base.pz + distancia * sin(cameraAngle * ARADIANES)
            );
            glm::vec3 center(
                base.px + 100.0f * cos((cameraAngle + 180.0f) * ARADIANES),
                base.py + altura,
                base.pz + 100.0f * sin((cameraAngle + 180.0f) * ARADIANES)
            );        
           view = glm::lookAt(eye, center, glm::vec3(0,1,0));
    }

    else{ // Isométrica
        projection = glm::ortho(-orthoSize * aspectRatio, orthoSize * aspectRatio, -orthoSize, orthoSize, 1.0f, 300.0f);
        glm::vec3 eye(0,30,60);
        view = glm::lookAt(eye, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0,1,0));
    }

    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

// Configuración de la cámara para el skybox
void configurarCamaraSkybox(GLuint shader) {

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), float(SCR_WIDTH) / SCR_HEIGHT, 0.1f, 500.0f);
    glm::mat4 view = glm::mat4(glm::mat3(glm::lookAt(
        glm::vec3(base.px, base.py, base.pz), // Posición de la cámara
        glm::vec3(base.px, base.py, base.pz) + glm::vec3(0.0f, 0.0f, -1.0f), // Dirección hacia adelante
        glm::vec3(0.0f, 1.0f, 0.0f) // Vector "arriba"
    ))); // Elimina la traslación de la vista

    glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, glm::value_ptr(view));
}

// Actualiza la iluminación en el shader
void actualizarIluminacion(){

    glUseProgram(shaderProgram);

    // Dirección de la luz: desde el centro hacia abajo y adelante
    glm::vec3 lightDir = glm::normalize(glm::vec3(0.0f, -1.0f, -1.0f));
    glm::vec3 lightColor = glm::vec3(1.0f);  // Blanca y potente
    glm::vec3 viewPos = glm::vec3(base.px, base.py, base.pz); // Posición de la cámara

    glUniform3fv(glGetUniformLocation(shaderProgram, "lightDir"), 1, glm::value_ptr(lightDir));
    glUniform3fv(glGetUniformLocation(shaderProgram, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(shaderProgram, "viewPos"), 1, glm::value_ptr(viewPos));
}

// Estructura para proyectiles
struct Proyectil{
    glm::vec3 posicion;   // Posición del proyectil
    glm::vec3 direccion;  // Dirección en la que se mueve
    float velocidad;      // Velocidad de movimiento
    bool activo;          // Si el proyectil está activo o no
    int from; //si es 0, es de la nave, si es 1 es enemigo
    GLuint textura;
};

// Variables globales para proyectiles
glm::vec3 posicionActual;
std::vector<Proyectil> proyectiles;  // Lista de proyectiles
glm::vec3 direccionCabina;

// Función para lanzar un proyectil
void lanzarProyectil(glm::vec3 posicion, int from, glm::vec3 direccion, float velocidad, GLuint textura){

    // Asegúrate de que el proyectil esté activo y en la posición correcta
    Proyectil proyectil;
    proyectil.posicion = posicion + glm::vec3(0.0f, 1.0f, 0.0f);  // La posición 
    proyectil.direccion = direccion;  // Dirección 
    proyectil.velocidad = velocidad;  // Define la velocidad del proyectil
    proyectil.activo = true;
    proyectil.from = from;
    proyectil.textura = textura; // Asigna la textura del proyectil aquí
    
    // Añadir el proyectil a la lista de proyectiles
    proyectiles.push_back(proyectil);
}

// Variable para controlar el tiempo entre disparos
float tiempoUltimoDisparo = 0.0f;
       
// Controla los inputs del teclado, los disparos
void procesarInput(GLFWwindow* window){

    float tiempoActual = glfwGetTime();  // o lo que uses para obtener el tiempo
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){

        if (tiempoActual - tiempoUltimoDisparo >= tiempoEntreDisparos){
            if (((modo_movimiento == 0) && (base.angulo_trans == 0.0f)) || (modo_movimiento == 1)){
                lanzarProyectil(posicionActual, 0, direccionCabina, 50.0f, disparo);// Tu función que lanza el proyectil
                tiempoUltimoDisparo = tiempoActual;
            }
        }
    }
}

// Manejo del teclado para cambiar cámara y controlar la nave y demás
void myTeclado(GLFWwindow *window){

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        cameraMode = 1;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        cameraMode = 2;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        cameraMode = 0;
    
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        fps = fps ? false : true;

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS){
        if ( fin && GAMEOVER && !WIN && !inicio){
            gameOver = true;
        } else if (fin && WIN && !GAMEOVER && !inicio){
            win = true;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS){
        if ( fin && !GAMEOVER && !WIN && inicio){
            fin = false;
            inicio = false;
        }
    }
    
    if (modo_movimiento){

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){

            base.velocidad = velocidadNave;
        } else {
            base.velocidad = 0.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){

            base.velocidad = -velocidadNave;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){

            cameraAngle -= 2.0f;
            base.angulo_trans += 2.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){

            cameraAngle += 2.0f;
            base.angulo_trans -= 2.0f;
        }

    } else {

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){

            cameraAngle = 90.0f;
            base.angulo_trans = 0.0f;
            base.velocidad = velocidadNave;
        } else {
            base.angulo_trans = 0.0f;
            base.velocidad = 0.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){

            cameraAngle = 90.0f;
            base.angulo_trans = 0.0f;
            base.velocidad = -velocidadNave;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){

            cameraAngle = 90.0f;
            base.angulo_trans = 90.0f;
            base.velocidad = velocidadNave;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){

            cameraAngle = 90.0f;
            base.angulo_trans = -90.0f;
            base.velocidad = velocidadNave;
        }
    }
}

// Actualiza el delta time y cuenta frames
void actualizarTiempo(){

    currentTime = glfwGetTime();
    nbtrames++;
    deltaTime = currentTime - lastTime;
    static float acumulador = 0.0f;
    acumulador += deltaTime;
    if (acumulador >= 1.0f){

        if (fps){
            std::cout << nbtrames << " frames/s\n";
        }
        nbtrames = 0;
        acumulador = 0.0f;
    }
    lastTime = currentTime;
}

// Limita el valor entre un mínimo y un máximo
float limitarValor(float valor, float min, float max) {
    return std::max(min, std::min(max, valor));
}

// Actualiza la posición de la nave
void actualizarMovimiento(){
    
    base.px += base.velocidad * sin(base.angulo_trans * ARADIANES) * deltaTime;
    base.pz += base.velocidad * cos(base.angulo_trans * ARADIANES) * deltaTime;
    anglewheel += base.velocidad;
    if(anglewheel > 360.0f)
        anglewheel -= 360.0f;
    
    base.px = limitarValor(base.px, -orthoSize * aspectRatio, orthoSize * aspectRatio);
    base.pz = limitarValor(base.pz, 1.0f, 70.0f);
}

// Inicializa el cubo y asigna su VAO a VAOCubo
void dibujarCubo(){

    glGenVertexArrays(1, &VAOCubo);
    unsigned int VBO_local, EBO_local;
    glGenBuffers(1, &VBO_local);
    glGenBuffers(1, &EBO_local);

    glBindVertexArray(VAOCubo);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_local);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_cubo1), vertices_cubo1, GL_STATIC_DRAW);

    // Posición: 3 floats, Color: 3 floats, Normales: 3 floats
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0); // posición
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); // normal
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))); // UV (ubicación 3)
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Función para actualizar la posición de los proyectiles y comprobar colisiones
void actualizarProyectiles(float deltaTime){

    for (size_t i = 0; i < proyectiles.size(); ++i){

        auto& proyectil = proyectiles[i];

        if (!proyectil.activo) continue;

        // Mover proyectil
        proyectil.posicion += proyectil.direccion * proyectil.velocidad * deltaTime;

        // Crear hitbox del proyectil
        Hitbox hitboxProy = calcularHitbox(proyectil.posicion, glm::vec3(0.5f));  // Tamaño del proyectil

        // Colisión con la nave (jugador)
        Hitbox hitboxNave = calcularHitbox(glm::vec3(base.px, base.py, base.pz), glm::vec3(2.0f));
        if (colisionAABB(hitboxProy, hitboxNave) && proyectil.from == 1) {
            proyectil.activo = false;
            fin = true;
            GAMEOVER = true;
            break;  // Salir del bucle, game over
        }

        // Colisión con enemigos
        for (auto& enemigo : enemigos) {
            if (!enemigo.activo) continue;

            Hitbox hitboxEnemigo = calcularHitbox(enemigo.posicion, enemigo.escala * glm::vec3(1.0f));
            if (colisionAABB(hitboxProy, hitboxEnemigo) && proyectil.from == 0) {
                proyectil.activo = false;
                enemigo.activo = false;
                enimgos_restantes--;
                if (enimgos_restantes == 0){
                    fin = true;
                    WIN = true;
                }
                break;  // Este proyectil ya impactó
            }
        }

        // Colisión con otros proyectiles
        for (size_t j = i + 1; j < proyectiles.size(); ++j) {
            auto& otro = proyectiles[j];
            if (!otro.activo) continue;
            if (proyectil.from == otro.from) continue;

            Hitbox hitboxOtro = calcularHitbox(otro.posicion, glm::vec3(0.5f));
            if (colisionAABB(hitboxProy, hitboxOtro)) {
                proyectil.activo = false;
                otro.activo = false;
                break; // Este proyectil se destruyó, salimos del inner loop
            }
        }

        // Fuera de límites
        if (proyectil.posicion.x > 100.0f || proyectil.posicion.x < -100.0f ||
            proyectil.posicion.z > 100.0f || proyectil.posicion.z < -100.0f) {
            proyectil.activo = false;
        }
    }
}

// Inicializa el VAO y VBO para la skybox
void inicializarSkybox(){

    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);

    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Función para dibujar la escena
void dibujarEscena(){

    // --- Limpiar la pantalla ---
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (fin) {
        // --- Modo GAME OVER ---
        glDisable(GL_DEPTH_TEST); // Desactivar depth test para que el cubo llene toda la pantalla
        
        // Configurar cámara estática apuntando al cubo
        glm::mat4 view = glm::lookAt(
            glm::vec3(0.0f, 0.0f, 5.0f), // Posición cámara
            glm::vec3(0.0f, 0.0f, 0.0f), // Mira al centro
            glm::vec3(0.0f, 1.0f, 0.0f)  // Vector arriba
        );
        
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH/(float)SCR_HEIGHT, 0.1f, 100.0f);
        
        // Usar un shader simple para la textura
        glUseProgram(shaderProgram);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        
        // Configurar el modelo como un cubo fino
        glm::mat4 modelGameOver = glm::mat4(1.0f);
        modelGameOver = glm::translate(modelGameOver, glm::vec3(0.0f, 0.0f, 0.0f)); // Posición del cubo
        modelGameOver = glm::rotate(modelGameOver, glm::radians(0.0f), glm::vec3(0, 1, 0)); // Rotación (puedes ajustar el ángulo si lo necesitas)
        modelGameOver = glm::scale(modelGameOver, glm::vec3(1.5f, 1.5f, 1.5f)); // Escala del cubo fino

        // Dibujar el cubo con textura
        if (GAMEOVER){
            pintarDisparos(shaderProgram, VAOCubo, 36, modelGameOver, gameOverTextura);
        } else if (WIN){
            pintarDisparos(shaderProgram, VAOCubo, 36, modelGameOver, winTextura);
        } else if (inicio){
            pintarDisparos(shaderProgram, VAOCubo, 36, modelGameOver, inicioTextura);
        }
        
        glEnable(GL_DEPTH_TEST);

    } else {

        // --- Pintar la Skybox ---
        glDepthFunc(GL_LEQUAL);

        glDepthMask(GL_FALSE);
        glUseProgram(skyboxShaderProgram);
    
        configurarCamaraSkybox(skyboxShaderProgram);

        glBindVertexArray(skyboxVAO);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glDepthMask(GL_TRUE);

        glDepthFunc(GL_LESS);

        // --- Actualizar el shader y configurar la cámara y la iluminacion ---
        glUseProgram(shaderProgram);
        actualizarIluminacion();
        configurarCamara(shaderProgram);

        // --- Dibujar nave ---
        glm::mat4 Tco = glm::translate(glm::mat4(1.0f), glm::vec3(base.px, base.py, base.pz));
        Tco = glm::rotate(Tco, (base.angulo_trans) * ARADIANES, glm::vec3(0,1,0));
        Tco = glm::rotate(Tco, glm::radians(180.0f), glm::vec3(0, 1, 0));
        Tco = glm::scale(Tco, glm::vec3(2.0f));

        posicionActual = glm::vec3(Tco[3]);
        direccionCabina = glm::normalize(glm::vec3(Tco[2]));

        dibujarObjeto(shaderProgram, nave.VAO, nave.indices.size(), Tco, glm::vec3(1.0f, 1.0f, 1.0f));

        // --- Enemigos ---
        float tiempoActual = glfwGetTime();

        for (auto &enemigo : enemigos) {
            if (!enemigo.activo) continue;

            if (tiempoActual - enemigo.tiempoUltimoDisparo >= intervaloDisparos) {
                lanzarProyectil(enemigo.posicion, 1, glm::vec3(0.0f, 0.0f, 1.0f), 10.0f, disparo1);
                enemigo.tiempoUltimoDisparo = tiempoActual;
            }

            enemigo.posicion.x += enemigo.velocidad;
            if (enemigo.posicion.x > 50.0f || enemigo.posicion.x < -50.0f)
                enemigo.velocidad = -enemigo.velocidad;

            glm::mat4 modelEnemigo = glm::translate(glm::mat4(1.0f), enemigo.posicion);
            modelEnemigo = glm::scale(modelEnemigo, glm::vec3(1.0f) * enemigo.escala);

            dibujarObjetoOBJ(shaderProgram, enemigo.objeto->VAO, enemigo.objeto->indices.size(), modelEnemigo, *(enemigo.objeto));
        }

        actualizarProyectiles(deltaTime);

        // --- Proyectiles ---
        for (const auto &proyectil : proyectiles){
            if (proyectil.activo) {
                glm::mat4 modelProyectil = glm::translate(glm::mat4(1.0f), proyectil.posicion);
                float angle = atan2(proyectil.direccion.x, proyectil.direccion.z);
                modelProyectil = glm::rotate(modelProyectil, angle, glm::vec3(0, 1, 0));
                modelProyectil = glm::scale(modelProyectil, glm::vec3(0.2f, 0.2f, 1.0f));

                pintarDisparos(shaderProgram, VAOCubo, 36, modelProyectil, proyectil.textura);
            }
        }
    }
}

// Función para mostrar el título del juego
void mostrarTitulo(){

    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\t\t\t██╗   ██╗███████╗ ██████╗     ██╗███╗   ██╗██╗   ██╗ █████╗ ██████╗ ███████╗██████╗ ███████╗\n";
    std::cout << "\t\t\t██║   ██║██╔════╝██╔════╝     ██║████╗  ██║██║   ██║██╔══██╗██╔══██╗██╔════╝██╔══██╗██╔════╝\n";
    std::cout << "\t\t\t██║   ██║███████╗██║          ██║██╔██╗ ██║██║   ██║███████║██║  ██║█████╗  ██████╔╝███████╗\n";
    std::cout << "\t\t\t██║   ██║╚════██║██║          ██║██║╚██╗██║╚██╗ ██╔╝██╔══██║██║  ██║██╔══╝  ██╔══██╗╚════██║\n";
    std::cout << "\t\t\t╚██████╔╝███████║╚██████╗     ██║██║ ╚████║ ╚████╔╝ ██║  ██║██████╔╝███████╗██║  ██║███████║\n";
    std::cout << "\t\t\t ╚═════╝ ╚══════╝ ╚═════╝     ╚═╝╚═╝  ╚═══╝  ╚═══╝  ╚═╝  ╚═╝╚═════╝ ╚══════╝╚═╝  ╚═╝╚══════╝\n";
    std::cout << "\n";
    std::cout << "\t\t\t                        👾   Pulsa ENTER para seguir...   🛸\n";
    std::cout << "\n";

    getchar();

    std::cout << "\t\t\t                            ========= CONTROLES =========\n";
    std::cout << "\t\t\t                               Movimiento: 🅆 🄰 🅂 🄳 ⌨️​\n";
    std::cout << "\t\t\t                               Disparar: [␣] ESPACIO 💥\n";
    std::cout << "\t\t\t                              Cambiar cámara: ➊ ➋ ➌ 📷\n";
    std::cout << "\t\t\t                              Ocultar/mostrar FPS: 🅀 🕒\n";
    std::cout << "\t\t\t                            Empezar a jugar (inicio): 🄴 🎮\n";
    std::cout << "\t\t\t                            Salir (pantallas finales): 🄵 🚫​\n";
    std::cout << "\t\t\t                               Cerrar el juego : [ESC] 🚪\n";
    std::cout << "\n";  
    std::cout << "\n";
    std::cout << "\t\t\t                       👾   Pulsa ENTER para comenzar...   🛸\n";

    getchar();

    int opcion = 0;

    do {
        std::cout << "\t\t\t                          ========= MENU INICIAL =========\n";
        std::cout << "\t\t\t                             👾 1 - Movimiento Recto 🛸\n";
        std::cout << "\t\t\t                           👾 2 - Movimiento con Giros 🛸\n";
        std::cout << "\t\t\t                            Seleccione una opcion (1-2): ";
        std::cin >> opcion;
    } while (opcion < 1 || opcion > 2);

    modo_movimiento = (opcion == 1) ? 0 : 1;
    std::cout << "\t\t\t                       Modo de movimiento seleccionado: " << (modo_movimiento == 0 ? "Recto" : "Con Giros") << std::endl;
    std::cout << "\n";
    std::cout << "\n";
}

// Funciones para mostrar GAME OVER y WIN
void mostrarGameOver(){

    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\t\t\t     ██████╗  █████╗ ███╗   ███╗███████╗     ██████╗ ██╗   ██╗███████╗██████╗ \n";
    std::cout << "\t\t\t    ██╔════╝ ██╔══██╗████╗ ████║██╔════╝    ██╔═══██╗██║   ██║██╔════╝██╔══██╗\n";
    std::cout << "\t\t\t    ██║  ███╗███████║██╔████╔██║█████╗      ██║   ██║██║   ██║█████╗  ██████╔╝\n";
    std::cout << "\t\t\t    ██║   ██║██╔══██║██║╚██╔╝██║██╔══╝      ██║   ██║╚██╗ ██╔╝██╔══╝  ██╔══██╗\n";
    std::cout << "\t\t\t    ╚██████╔╝██║  ██║██║ ╚═╝ ██║███████╗    ╚██████╔╝ ╚████╔╝ ███████╗██║  ██║\n";
    std::cout << "\t\t\t     ╚═════╝ ╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝     ╚═════╝   ╚═══╝  ╚══════╝╚═╝  ╚═╝\n";
    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\t\t\t                                👾🛸      :(      🛸👾  \n";
    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\n";
}

void mostrarWin(){

    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\t\t\t            ██╗   ██╗ ██████╗ ██╗   ██╗    ██╗    ██╗ ██████╗ ███╗   ██╗\n";
    std::cout << "\t\t\t            ╚██╗ ██╔╝██╔═══██╗██║   ██║    ██║    ██║██╔═══██╗████╗  ██║\n";
    std::cout << "\t\t\t             ╚████╔╝ ██║   ██║██║   ██║    ██║ █╗ ██║██║   ██║██╔██╗ ██║\n";
    std::cout << "\t\t\t              ╚██╔╝  ██║   ██║██║   ██║    ██║███╗██║██║   ██║██║╚██╗██║\n";
    std::cout << "\t\t\t               ██║   ╚██████╔╝╚██████╔╝    ╚███╔███╔╝╚██████╔╝██║ ╚████║\n";
    std::cout << "\t\t\t               ╚═╝    ╚═════╝  ╚═════╝      ╚══╝╚══╝  ╚═════╝ ╚═╝  ╚═══╝\n";
    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\t\t\t                                👾🛸      :)      🛸👾  \n";
    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\n";
}

// Función para elegir la dificultad
void elegirDificultad(){

    int opcion = 0;
    int dificultad;

    do {
        std::cout << "\t\t\t                          ========= DIFICULTAD =========\n";
        std::cout << "\t\t\t                                    1 - Facil 🛸👾\n";
        std::cout << "\t\t\t                                    2 - Medio 🛸👾\n";
        std::cout << "\t\t\t                                   3 - Difícil 🛸👾\n";
        std::cout << "\t\t\t                            Seleccione una opcion (1-3): ";
        std::cin >> opcion;
    } while (opcion < 1 || opcion > 3);

    dificultad = opcion;
    std::cout << "\t\t\t                              Dificultad seleccionada: "  << (dificultad == 0 ? "Facil" : (dificultad == 1 ? "Medio" : "Dificil"))  << std::endl;
    std::cout << "\n";
    std::cout << "\n";

    inicializarDificultad(dificultad);
    std::cout << "\t\t\t                       Dificultad inicializada correctamente." << std::endl;
    std::cout << "\n";

    inicializarEnemigos();
}

// ================== Función main ==================
int main(int argc, char** argv){

    (void)argc;
    directorioBase = obtenerDirectorioEjecutable(argv[0]);

    // Menú por terminal
    mostrarTitulo();

    // Inicializar la dificultad
    elegirDificultad();

    // Inicialización de GLFW y creación de ventana
    glfwInit();

    // Obtén el monitor principal y su modo de video
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    // Asigna el ancho y alto de la pantalla
    SCR_WIDTH = mode->width;
    SCR_HEIGHT = mode->height;

    // Configuración de la ventana
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "USC Invaders", NULL, NULL);

    if (!window){
        std::cerr << "Error al crear la ventana GLFW\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Cargar GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cerr << "Error al cargar GLAD\n";
        return -1;
    }
    
    // Configuraciones básicas de OpenGL
    glClearDepth(1.0f);
    glClearColor(0, 0, 0, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
  
    inicializarSkybox();

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Compilar Shaders
    shaderProgram = setShaders(ruta("shaders/shader.vert").c_str(), ruta("shaders/shader.frag").c_str());
    if (shaderProgram == 0){
        std::cerr << "Error al compilar los shaders\n";
        return -1;
    }

    skyboxShaderProgram = setShaders(ruta("shaders/skybox.vert").c_str(), ruta("shaders/skybox.frag").c_str());
    if (skyboxShaderProgram == 0){
        std::cerr << "Error al compilar los shaders\n";
        return -1;
    }

    // 1) activar blending para texturas con alfa
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // 2) cargar texturas
    disparo = cargarTextura(ruta("assets/textures/azul.jpg"));
    if (disparo == 0){
        std::cerr << "Error al cargar la textura del suelo\n";
        return -1;
    }

    disparo1 = cargarTextura(ruta("assets/textures/rojo.jpg"));
    if (disparo1 == 0){
        std::cerr << "Error al cargar la textura del suelo\n";
        return -1;
    }

    gameOverTextura = cargarTextura(ruta("assets/textures/gameover.jpg"));
    if (gameOverTextura == 0){
        std::cerr << "Error al cargar la textura del suelo\n";
        return -1;
    }

    winTextura = cargarTextura(ruta("assets/textures/win.jpg"));
    if (winTextura == 0){
        std::cerr << "Error al cargar la textura del suelo\n";
        return -1;
    }

    inicioTextura = cargarTextura(ruta("assets/textures/inicio.jpg"));
    if (inicioTextura == 0){
        std::cerr << "Error al cargar la textura del suelo\n";
        return -1;
    }

    // 3) informar al shader que el sampler 0 = ourTexture
    glUseProgram(shaderProgram);
    glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0);

    // Inicialización de controles y geometrías
    myTeclado(window);    
    dibujarCubo();
    base.VAO = VAOCubo;
    cabina.VAO = VAOCubo;
    brazo.VAO  = VAOCubo;
    articulacion.VAO = VAOCubo;

    // Cargar los modelos OBJ
    if (!cargarObj(ruta("assets/models/nave.obj"), nave)){
        std::cerr << "No se pudo cargar el modelo OBJ\n";
        return -1;
    }
    inicializarBuffersObj(nave);

    // Cargar OBJ de los invaders
    if (!cargarObj(ruta("assets/models/invader_2.obj"), invader)){
        std::cerr << "No se pudo cargar el modelo invader.obj\n";
        return -1;
    }
    inicializarBuffersObj(invader);

    if (!cargarObj(ruta("assets/models/invader_4.obj"), invader1)){
        std::cerr << "No se pudo cargar el modelo invader1.obj\n";
        return -1;
    }
    inicializarBuffersObj(invader1);

    if (!cargarObj(ruta("assets/models/invader_5.obj"), invader2)){
        std::cerr << "No se pudo cargar el modelo invader2.obj\n";
        return -1;
    }
    inicializarBuffersObj(invader2);

    if (!cargarObj(ruta("assets/models/master_invader.obj"), invader3)){
        std::cerr << "No se pudo cargar el modelo invader3.obj\n";
        return -1;
    }
    inicializarBuffersObj(invader3);

    cubemapTexture = loadCubemap(faces);
    if (cubemapTexture == 0){
        std::cerr << "Error al cargar la textura del cubo\n";
        return -1;
    }

    // Bucle principal
    while (!glfwWindowShouldClose(window)){

        procesarInput(window);
        myTeclado(window);
        actualizarTiempo();
        actualizarMovimiento();
        glUseProgram(shaderProgram);
        dibujarEscena();
        
        // Printemaos la posición actual de la nave para debug
        //std::cout << posicionActual.x << ", " << posicionActual.y << ", " << posicionActual.z << std::endl;

        if (gameOver){ // si el juego ha terminado
            mostrarGameOver();
            break;
        }

        if (win){ // si el juego ha terminado
            mostrarWin();
            break;
        }
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Liberar recursos
    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &VAO_obj);
    glDeleteBuffers(1, &VBO_obj);
    glDeleteBuffers(1, &EBO_obj);
    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height){

	// Cuando la ventana cambia de tamaño, actualiza el viewport
    // El viewport se establece en píxeles, por lo que el ancho y la altura
    // serán los valores de la ventana, que en pantallas retina
    glViewport(0, 0, width, height);    
    aspectRatio = static_cast<float>(width) / static_cast<float>(height);
    // Recalcular la matriz de proyección si estás usando una
}
