#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 UV;

uniform vec3 uLightPos;
uniform vec3 uCamPos;
uniform sampler2D uTexture;
uniform float uHumidity;

void main() {
    vec3 color = texture(uTexture, UV).rgb;

    float darken = 1.0 - 0.3 * uHumidity;
    color *= darken;

    vec3 ambient = 0.3 * color;

    vec3 lightDir = normalize(uLightPos - FragPos);
    float diff = max(dot(Normal, lightDir), 0.0);
    vec3 diffuse = diff * color;

    vec3 viewDir = normalize(uCamPos - FragPos);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(Normal, halfDir), 0.0), 16.0);
    vec3 specular = vec3(0.4) * spec;

    FragColor = vec4(ambient + diffuse + specular, 1.0);
}
