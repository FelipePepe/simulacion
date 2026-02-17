#ifndef GL_UTILS_H
#define GL_UTILS_H

unsigned int gl_compile_shader(const char* vertex_src, const char* fragment_src);
void gl_check_error(const char* where);
void gl_draw_line(float x1, float y1, float x2, float y2, float r, float g, float b, float thickness);
void gl_draw_circle(float x, float y, float radius, float r, float g, float b, int segments);
void gl_draw_rect(float x, float y, float w, float h, float r, float g, float b);

#endif // GL_UTILS_H
