#version 330 core

in vec3 frag_position;
in vec3 frag_normal;
in vec2 frag_texcoord;

in vec4 frag_light_position;
in vec4 frag_relative_position;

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

uniform vec3 color;
uniform vec3 view_position;

uniform bool fog;
uniform bool textured;
uniform bool fullbright;

uniform sampler2D shadow_map;

out vec4 frag_color;

vec3 pattern()
{
    vec3 first_color = vec3(0.65, 0.65, 0.65);
    vec3 second_color = vec3(0.75, 0.75, 0.75);

    float tiling = 50.0;

    float x = floor(frag_texcoord.x * tiling);
    float y = floor(frag_texcoord.y * tiling);

    float checker = mod(x + y, 2.0);

    return mix(first_color, second_color, checker);
}

vec3 base_color = textured ? pattern() : color;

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

    float shadow = 0.0;

    vec3 light_coordinates = frag_light_position.xyz / frag_light_position.w;

    if (light_coordinates.z <= 1.0)
    {
        light_coordinates = (light_coordinates + 1.0) / 2.0;

        float bias = max(0.0005, 0.005 * (1.0 - dot(normal, light_direction)));

        int sample_radius = 2;

        vec2 texel_size = 1.0 / textureSize(shadow_map, 0);

        for (int y = -sample_radius; y <= sample_radius; y++)
        {
            for (int x = -sample_radius; x <= sample_radius; x++)
            {
                float closest = texture(shadow_map, light_coordinates.xy + vec2(x, y) * texel_size).r;

                if (light_coordinates.z > closest + bias)
                {
                    shadow += 1.0;
                }
            }
        }

        shadow /= pow((sample_radius * 2 + 1), 2);
    }

    return (diffuse + specular) * (1.0 - shadow);
}

void apply_fog()
{
    // linear fog
    const float fog_start = 10.0;
    const float fog_end = 75.0;

    const vec4 sky_color = vec4(0.1, 0.1, 0.1, 1.0);

    float distance = length(frag_relative_position.xyz);
    float visibility = clamp((fog_end - distance) / (fog_end - fog_start), 0.0, 1.0);

    frag_color = mix(sky_color, frag_color, visibility);
}

void main()
{
    vec3 total = base_color;

    if (!fullbright)
    {
        total = calculate_ambient(ambient) + calculate_directional(directional);
    }

    frag_color = vec4(total, 1.0);

    if (fog)
    {
        apply_fog();
    }
}
