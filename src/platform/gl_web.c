#include "gl.h"

#ifdef __EMSCRIPTEN__
#include <stdint.h>

/* The game currently uses one vertex-buffer binding (binding zero). */
static GLsizei om_vertex_stride;
static GLintptr om_vertex_offset;

/* Remember the target supplied to glCreateTextures. */
#define OM_TEXTURE_TARGET_LIMIT 65536
static GLenum om_texture_targets[OM_TEXTURE_TARGET_LIMIT];

static GLenum om_texture_target(GLuint texture)
{
    if (texture < OM_TEXTURE_TARGET_LIMIT && om_texture_targets[texture] != 0) {
        return om_texture_targets[texture];
    }
    return GL_TEXTURE_2D;
}

/* Program-uniform operations become ordinary uniforms on the selected program. */
void om_glProgramUniform1i(GLuint p, GLint l, GLint x)
{ glUseProgram(p); glUniform1i(l, x); }

void om_glProgramUniform1f(GLuint p, GLint l, GLfloat x)
{ glUseProgram(p); glUniform1f(l, x); }

void om_glProgramUniform2f(GLuint p, GLint l, GLfloat x, GLfloat y)
{ glUseProgram(p); glUniform2f(l, x, y); }

void om_glProgramUniform3f(GLuint p, GLint l, GLfloat x, GLfloat y, GLfloat z)
{ glUseProgram(p); glUniform3f(l, x, y, z); }

void om_glProgramUniform4f(GLuint p, GLint l, GLfloat x, GLfloat y, GLfloat z, GLfloat w)
{ glUseProgram(p); glUniform4f(l, x, y, z, w); }

void om_glProgramUniformMatrix4fv(GLuint p, GLint l, GLsizei n, GLboolean t, const GLfloat *v)
{ glUseProgram(p); glUniformMatrix4fv(l, n, t, v); }

void om_glProgramUniform1fv(GLuint p, GLint l, GLsizei n, const GLfloat *v)
{ glUseProgram(p); glUniform1fv(l, n, v); }

void om_glProgramUniform3fv(GLuint p, GLint l, GLsizei n, const GLfloat *v)
{ glUseProgram(p); glUniform3fv(l, n, v); }

void om_glProgramUniform4fv(GLuint p, GLint l, GLsizei n, const GLfloat *v)
{ glUseProgram(p); glUniform4fv(l, n, v); }

/* Buffer objects */
void om_glCreateBuffers(GLsizei n, GLuint *buffers)
{ glGenBuffers(n, buffers); }

void om_glNamedBufferStorage(GLuint buffer, GLsizeiptr size, const void *data, GLbitfield flags)
{
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, size, data,
                 (flags & GL_DYNAMIC_STORAGE_BIT) ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
}

void om_glNamedBufferData(GLuint buffer, GLsizeiptr size, const void *data, GLenum usage)
{
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, size, data, usage);
}

void om_glNamedBufferSubData(GLuint buffer, GLintptr offset, GLsizeiptr size, const void *data)
{
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferSubData(GL_ARRAY_BUFFER, offset, size, data);
}

/* Vertex arrays: all current OpenMizzurna attributes use binding zero. */
void om_glCreateVertexArrays(GLsizei n, GLuint *arrays)
{ glGenVertexArrays(n, arrays); }

void om_glVertexArrayVertexBuffer(GLuint vao, GLuint binding, GLuint buffer,
                                   GLintptr offset, GLsizei stride)
{
    (void)binding;
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    om_vertex_stride = stride;
    om_vertex_offset = offset;
}

void om_glEnableVertexArrayAttrib(GLuint vao, GLuint index)
{
    glBindVertexArray(vao);
    glEnableVertexAttribArray(index);
}

void om_glVertexArrayAttribFormat(GLuint vao, GLuint index, GLint size, GLenum type,
                                  GLboolean normalized, GLuint relative_offset)
{
    glBindVertexArray(vao);
    glVertexAttribPointer(index, size, type, normalized, om_vertex_stride,
                          (const void *)(uintptr_t)(om_vertex_offset + relative_offset));
}

void om_glVertexArrayAttribBinding(GLuint vao, GLuint index, GLuint binding)
{
    /* glVertexAttribPointer associates the attribute with the currently bound array buffer. */
    (void)vao;
    (void)index;
    (void)binding;
}

/* Texture objects */
void om_glCreateTextures(GLenum target, GLsizei n, GLuint *textures)
{
    GLsizei i;
    glGenTextures(n, textures);
    for (i = 0; i < n; ++i) {
        if (textures[i] < OM_TEXTURE_TARGET_LIMIT) {
            om_texture_targets[textures[i]] = target;
        }
    }
}

void om_glTextureStorage2D(GLuint texture, GLsizei levels, GLenum format,
                            GLsizei width, GLsizei height)
{
    GLenum target = om_texture_target(texture);
    glBindTexture(target, texture);
    glTexStorage2D(target, levels, format, width, height);
}

void om_glTextureSubImage2D(GLuint texture, GLint level, GLint x, GLint y,
                            GLsizei width, GLsizei height, GLenum format,
                            GLenum type, const void *pixels)
{
    GLenum target = om_texture_target(texture);
    glBindTexture(target, texture);
    glTexSubImage2D(target, level, x, y, width, height, format, type, pixels);
}

void om_glTextureParameteri(GLuint texture, GLenum pname, GLint value)
{
    GLenum target = om_texture_target(texture);
    glBindTexture(target, texture);
    glTexParameteri(target, pname, value);
}

void om_glTextureParameterf(GLuint texture, GLenum pname, GLfloat value)
{
    GLenum target = om_texture_target(texture);
    glBindTexture(target, texture);
    glTexParameterf(target, pname, value);
}

void om_glBindTextureUnit(GLuint unit, GLuint texture)
{
    GLenum target = om_texture_target(texture);
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(target, texture);
}

void om_glGenerateTextureMipmap(GLuint texture)
{
    GLenum target = om_texture_target(texture);
    glBindTexture(target, texture);
    glGenerateMipmap(target);
}

/* Named framebuffer clears. Preserve the currently bound framebuffer. */
void om_glClearNamedFramebufferfv(GLuint framebuffer, GLenum buffer, GLint drawbuffer,
                                  const GLfloat *value)
{
    GLint previous = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previous);
    if ((GLuint)previous != framebuffer) {
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    }
    glClearBufferfv(buffer, drawbuffer, value);
    if ((GLuint)previous != framebuffer) {
        glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)previous);
    }
}

void om_glClearNamedFramebufferfi(GLuint framebuffer, GLenum buffer, GLint drawbuffer,
                                  GLfloat depth, GLint stencil)
{
    GLint previous = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previous);
    if ((GLuint)previous != framebuffer) {
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    }
    glClearBufferfi(buffer, drawbuffer, depth, stencil);
    if ((GLuint)previous != framebuffer) {
        glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)previous);
    }
}

/* GLES 3 exposes glReadPixels rather than desktop glReadnPixels. */
void om_glReadnPixels(GLint x, GLint y, GLsizei width, GLsizei height,
                      GLenum format, GLenum type, GLsizei buffer_size, void *data)
{
    (void)buffer_size;
    glReadPixels(x, y, width, height, format, type, data);
}
#endif
