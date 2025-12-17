#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;

uniform mat4 uMVP;
uniform mat4 uModel;
uniform mat3 uNormalMat;

out vec3 FragPos;
out vec3 Normal;
out vec2 UV;

void main() {
    FragPos = vec3(uModel * vec4(aPos, 1.0));
    Normal = normalize(uNormalMat * aNormal);
    UV = aUV;

    gl_Position = uMVP * vec4(aPos, 1.0);
}
