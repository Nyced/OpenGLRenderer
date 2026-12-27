#version 330 core
layout (location = 0) in vec3 aPos;

out vec4 vertexColor;
uniform float time;

void main()
{
	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
	vertexColor = vec4(0.6, (1 + sin(time))/2, (1 + aPos.y)/2, 1.0);
}