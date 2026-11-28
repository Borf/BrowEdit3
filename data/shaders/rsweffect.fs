#version 330

uniform sampler2D s_texture;

uniform float discardValue;
uniform int comparisonFunc;
uniform int discardBlack;
uniform bool fullScreenTexture;

in vec2 texCoord;
in vec4 color;

out vec4 fragColor;

void main()
{
	vec4 output = fullScreenTexture ? vec4(1, 1, 1, 1) : texture2D(s_texture, texCoord);
	
	if (discardBlack == 1 && output.r == 0 && output.g == 0 && output.b == 0) {
		discard;
	}
	
	output *= color;
	
	if (comparisonFunc == 0 && output.a < discardValue) {
        discard;
    }
	
	if (comparisonFunc == 1 && output.a >= discardValue) {
        discard;
    }
	
	fragColor = output;
}
