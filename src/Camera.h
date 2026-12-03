#ifndef GAMEOFLIFECLONE_CAMERA_H
#define GAMEOFLIFECLONE_CAMERA_H

struct Vec2 {
    double x, y;
};

// 2D orthographic camera.
// World space: 1 unit = 1 cell, x grows to the right, y grows DOWNWARDS
// (same as screen/window coordinates and the cell array rows).
// The camera does not know about the grid at all, so it keeps working
// unchanged once the grid becomes infinite.
class Camera {
public:
    Camera() = default;

    // size of the window in screen coordinates (glfwGetWindowSize)
    void setViewportSize(int width, int height);

    // centre the given world rectangle and zoom so that it fits into the window
    void fit(double world_x, double world_y, double world_w, double world_h);

    // move the view by a mouse delta in screen pixels (drag: content follows the cursor)
    void pan(double dx_screen, double dy_screen);

    // zoom by factor (>1 = zoom in), keeping the world point under the cursor fixed
    void zoomAt(double factor, double cursor_x, double cursor_y);

    // window coordinates (glfwGetCursorPos) -> world coordinates (cells)
    Vec2 screenToWorld(double screen_x, double screen_y) const;
    // world coordinates -> window coordinates
    Vec2 worldToScreen(double world_x, double world_y) const;

    // column-major 4x4 matrix for glUniformMatrix4fv (world -> clip space)
    void viewProjection(float out[16]) const;

    Vec2   center() const { return m_center; }
    double zoom()   const { return m_zoom; }

    static constexpr double MIN_ZOOM = 0.5;    // screen pixels per cell
    static constexpr double MAX_ZOOM = 200.0;

private:
    Vec2   m_center{0.0, 0.0};  // world position in the middle of the window
    double m_zoom = 10.0;       // screen pixels per cell
    int    m_viewport_w = 1;
    int    m_viewport_h = 1;
};

#endif