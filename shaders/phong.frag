#version 330 core

in vec3 frag_position;
in vec3 frag_normal;

struct Ambient
{
    vec3 color;
    float intensity;
};

struct Directional
{
    vec3 direction;
    vec3 color;
    float intensity;
};

uniform Ambient ambient;
uniform Directional directional;

uniform vec3 view_position;
uniform vec3 base_color;

uniform bool fullbright;

out vec4 frag_color;

vec3 calculate_ambient(Ambient light)
{
    return light.color * light.intensity * base_color;
}

vec3 calculate_directional(Directional light)
{
    vec3 normal = normalize(frag_normal);

    vec3 light_direction = normalize(-light.direction);

    // Lambert's cosine law
    float lambertian = max(0.0, dot(normal, light_direction));

    // intensity of the specular highlight
    float specular_exponent = 48.0;

    float specular_highlight = 0.0;

    // if there is no diffuse lighting hitting the surface, don't bother calculating the specular
    if (lambertian != 0.0)
    {
        vec3 view_direction = normalize(view_position - frag_position);
//      vec3 reflect_direction = reflect(-light_direction, normal);
        vec3 halfway = normalize(view_direction + light_direction);

        specular_highlight = pow(max(0.0, dot(halfway, normal)), specular_exponent);
//      specular_highlight = pow(max(0.0, dot(reflect_direction, view_direction)), specular_exponent);
    }

    vec3 diffuse  = light.color * light.intensity * lambertian * base_color;
    vec3 specular = light.color * light.intensity * specular_highlight;

    return diffuse + specular;
}

void main()
{
    vec3 total = base_color;

    if (!fullbright)
    {
        total = calculate_ambient(ambient) + calculate_directional(directional);
    }

    frag_color = vec4(total, 1.0);
}
