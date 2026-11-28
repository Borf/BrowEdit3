#version 330 core

layout (location = 0) in vec4 a_position;
layout (location = 1) in vec4 a_color;
layout (location = 2) in uint a_specular;
layout (location = 3) in vec2 a_texture;

uniform float m_halfWidth;
uniform float m_halfHeight;
uniform bool flip;

out vec2 texCoord;
out vec4 color;

void main()
{
	texCoord = a_texture;
    color = a_color.bgra;
	
	float ndcX = a_position.x / m_halfWidth - 1.0f;
	float ndcY = 1.0f - a_position.y / m_halfHeight;
	
	if (flip)
		ndcY = -ndcY;
		
	float ndcZ = a_position.z * 2.0f - 1.0f;
	
	gl_Position = vec4(ndcX, ndcY, ndcZ, 1);
}
