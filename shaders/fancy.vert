#version 330 core
layout (location = 0) in vec3 aPos;

uniform vec3 fancyColor;
out vec4 vertexColor;
uniform float time;

void main()
{
	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
	vertexColor = vec4(fancyColor, 1.0);
}