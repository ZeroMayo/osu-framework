#ifndef BACKDROP_BLUR_UTILS_H
#define BACKDROP_BLUR_UTILS_H

#include "sh_Masking.h"

// Combines content with the blurred backdrop behind it.
// texel: the content colour (straight alpha), without the draw colour applied.
// backdrop: the blurred backdrop colour, as sampled from the effect buffer.
lowp vec4 blendWithBackdrop(lowp vec4 texel, lowp vec4 backdrop, mediump vec2 texCoord, lowp float maskCutoff, lowp float backdropOpacity, lowp float backdropTintStrength)
{
    // Regions of the content which are too transparent (e.g. shadows) do not receive a backdrop.
    if (texel.a <= maskCutoff)
    {
        lowp vec4 roundedColour = getRoundedColor(texel, texCoord);
        roundedColour.rgb *= roundedColour.a;
        return roundedColour;
    }

    lowp vec4 foreground = texel * v_Colour;
    foreground.rgb *= foreground.a;
    lowp vec4 background = backdrop * backdropOpacity;

    if (foreground.a > 0.0)
    {
        // Tint the premultiplied backdrop directly, without unpremultiplying it.
        background.rgb *= mix(vec3(1.0), texel.rgb * v_Colour.rgb, backdropTintStrength * foreground.a);
    }

    lowp vec4 result = foreground + background * (1.0 - foreground.a);

    // Apply the masking factor to both premultiplied colour and alpha.
    if (g_IsMasking || v_BlendRange != vec2(0.0))
    {
        lowp float maskFactor = v_Colour.a > 0.0 ? getRoundedColor(vec4(1.0), texCoord).a / v_Colour.a : 0.0;
        result *= maskFactor;
    }

    return result;
}

#endif
