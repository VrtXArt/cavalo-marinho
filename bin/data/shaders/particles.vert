#version 120

uniform mat4 modelViewProjectionMatrix;

attribute vec4 vertex;
attribute vec4 color;
attribute vec2 texCoord;

varying vec4 vertColor;
varying vec2 vertTexCoord;

void main() {
    vertColor = color;
    vertTexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vertex;
}
