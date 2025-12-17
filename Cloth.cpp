#include "Cloth.h"
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
void Cloth::createCloth(int nx, int ny,
    float width, float height,
    float mass ,
    float globalDrag,
    float stiffness,
    int iterations
)
{
    clothShader = Shader("shaders/Cloth.vert", "shaders/Cloth.frag");

    clothMesh = Mesh::makeClothGrid(nx, ny, width, height);

    clothPhysics.nx = nx; clothPhysics.ny = ny; clothPhysics.width = width; clothPhysics.height = height;
    clothPhysics.buildGrid();
    
    glGenTextures(1, &texCloth);
    glBindTexture(GL_TEXTURE_2D, texCloth);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int texW, texH, texChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load("textures/fabric.jpg", &texW, &texH, &texChannels, 0);
    if (data) {
        GLenum format = texChannels == 3 ? GL_RGB : GL_RGBA;
        glTexImage2D(GL_TEXTURE_2D, 0, format, texW, texH, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else {
        std::cerr << "Failed to load fabric texture\n";
    }
    stbi_image_free(data);
}

void Cloth::translateCloth(const glm::vec3& offset)
{
    clothPhysics.translate(offset);
    clothMesh.updatePositionsAndNormals(clothPhysics.getPositions(), clothPhysics.normals);
}

void Cloth::simulate(float dt, const glm::vec3& windDir, float windSpeed)
{
    clothPhysics.simulate(dt, windDir, windSpeed);
    clothMesh.updatePositionsAndNormals(clothPhysics.getPositions(), clothPhysics.normals);
}

    void Cloth::shader(glm::mat4 mvp, glm::mat4 model, glm::vec3 camPos, glm::vec3 lightPos) const
    {
        clothShader.use();
        clothShader.setMat4("uMVP", mvp);
        clothShader.setMat4("uModel", model);
        clothShader.setVec3("uCamPos", camPos);
        clothShader.setMat3("uNormalMat", glm::mat3(glm::transpose(glm::inverse(model))));
        clothShader.setVec3("uLightPos", lightPos);

        clothShader.setFloat("uHumidity", clothPhysics.humidity);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texCloth);
        clothShader.setInt("uTexture", 0);
    }

void Cloth::draw()
{
    clothMesh.draw();
}
