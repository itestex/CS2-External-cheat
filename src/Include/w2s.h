#pragma once

#include "../Include/T3XDvec.h"
#include <imgui.h>

struct view_matrix_t {
    float matrix[4][4];
};

bool w2s(const ImVec2& screen_size, const Vec3& pos, Vec2& out, const view_matrix_t& vm) {
    float x = vm.matrix[0][0] * pos.x + vm.matrix[0][1] * pos.y + vm.matrix[0][2] * pos.z + vm.matrix[0][3];
    float y = vm.matrix[1][0] * pos.x + vm.matrix[1][1] * pos.y + vm.matrix[1][2] * pos.z + vm.matrix[1][3];
    float w = vm.matrix[3][0] * pos.x + vm.matrix[3][1] * pos.y + vm.matrix[3][2] * pos.z + vm.matrix[3][3];

    if (w < 0.01f)
        return false;

    float inv_w = 1.f / w;
    x *= inv_w;
    y *= inv_w;

    out.x = screen_size.x * 0.5f + 0.5f * x * screen_size.x;
    out.y = screen_size.y * 0.5f - 0.5f * y * screen_size.y;

    return true;
}
