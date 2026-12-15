out vec4 FragColor;

in vec3 TexCoords;

uniform sampler2D skybox[6];

vec4 SampleSkybox(int idx, vec2 uv)
{
    if (idx == 0) return texture(skybox[0], uv);
    if (idx == 1) return texture(skybox[1], uv);
    if (idx == 2) return texture(skybox[2], uv);
    if (idx == 3) return texture(skybox[3], uv);
    if (idx == 4) return texture(skybox[4], uv);
    return texture(skybox[5], uv);
}

void main()
{    
    int index=0;
    vec2 uv=ComputeCubeMapUV(TexCoords, index);
    FragColor = SampleSkybox(index, uv);
}