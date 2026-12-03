/* OpenGL 4.6 core: the functions past GL 1.1 are loaded at start-up (gl_load, after the context
 * exists) into pointers; the macros below let the code call them by their usual names. */
#ifndef GL_H
#define GL_H

#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#include <stdint.h>

#ifndef GL_DYNAMIC_STORAGE_BIT
#define GL_DYNAMIC_STORAGE_BIT 0x0100
#endif

/* OpenGL 4.5 direct-state-access compatibility functions implemented with GLES 3. */
void om_glProgramUniform1i(GLuint, GLint, GLint);
void om_glProgramUniform1f(GLuint, GLint, GLfloat);
void om_glProgramUniform2f(GLuint, GLint, GLfloat, GLfloat);
void om_glProgramUniform3f(GLuint, GLint, GLfloat, GLfloat, GLfloat);
void om_glProgramUniform4f(GLuint, GLint, GLfloat, GLfloat, GLfloat, GLfloat);
void om_glProgramUniformMatrix4fv(GLuint, GLint, GLsizei, GLboolean, const GLfloat *);
void om_glProgramUniform1fv(GLuint, GLint, GLsizei, const GLfloat *);
void om_glProgramUniform3fv(GLuint, GLint, GLsizei, const GLfloat *);
void om_glProgramUniform4fv(GLuint, GLint, GLsizei, const GLfloat *);

void om_glCreateBuffers(GLsizei, GLuint *);
void om_glNamedBufferStorage(GLuint, GLsizeiptr, const void *, GLbitfield);
void om_glNamedBufferData(GLuint, GLsizeiptr, const void *, GLenum);
void om_glNamedBufferSubData(GLuint, GLintptr, GLsizeiptr, const void *);

void om_glCreateVertexArrays(GLsizei, GLuint *);
void om_glEnableVertexArrayAttrib(GLuint, GLuint);
void om_glVertexArrayAttribFormat(GLuint, GLuint, GLint, GLenum, GLboolean, GLuint);
void om_glVertexArrayAttribBinding(GLuint, GLuint, GLuint);
void om_glVertexArrayVertexBuffer(GLuint, GLuint, GLuint, GLintptr, GLsizei);

void om_glCreateTextures(GLenum, GLsizei, GLuint *);
void om_glTextureStorage2D(GLuint, GLsizei, GLenum, GLsizei, GLsizei);
void om_glTextureSubImage2D(GLuint, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *);
void om_glTextureParameteri(GLuint, GLenum, GLint);
void om_glTextureParameterf(GLuint, GLenum, GLfloat);
void om_glBindTextureUnit(GLuint, GLuint);
void om_glGenerateTextureMipmap(GLuint);

void om_glClearNamedFramebufferfv(GLuint, GLenum, GLint, const GLfloat *);
void om_glClearNamedFramebufferfi(GLuint, GLenum, GLint, GLfloat, GLint);
void om_glReadnPixels(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLsizei, void *);

#define glProgramUniform1i om_glProgramUniform1i
#define glProgramUniform1f om_glProgramUniform1f
#define glProgramUniform2f om_glProgramUniform2f
#define glProgramUniform3f om_glProgramUniform3f
#define glProgramUniform4f om_glProgramUniform4f
#define glProgramUniformMatrix4fv om_glProgramUniformMatrix4fv
#define glProgramUniform1fv om_glProgramUniform1fv
#define glProgramUniform3fv om_glProgramUniform3fv
#define glProgramUniform4fv om_glProgramUniform4fv

#define glCreateBuffers om_glCreateBuffers
#define glNamedBufferStorage om_glNamedBufferStorage
#define glNamedBufferData om_glNamedBufferData
#define glNamedBufferSubData om_glNamedBufferSubData

#define glCreateVertexArrays om_glCreateVertexArrays
#define glEnableVertexArrayAttrib om_glEnableVertexArrayAttrib
#define glVertexArrayAttribFormat om_glVertexArrayAttribFormat
#define glVertexArrayAttribBinding om_glVertexArrayAttribBinding
#define glVertexArrayVertexBuffer om_glVertexArrayVertexBuffer

#define glCreateTextures om_glCreateTextures
#define glTextureStorage2D om_glTextureStorage2D
#define glTextureSubImage2D om_glTextureSubImage2D
#define glTextureParameteri om_glTextureParameteri
#define glTextureParameterf om_glTextureParameterf
#define glBindTextureUnit om_glBindTextureUnit
#define glGenerateTextureMipmap om_glGenerateTextureMipmap

#define glClearNamedFramebufferfv om_glClearNamedFramebufferfv
#define glClearNamedFramebufferfi om_glClearNamedFramebufferfi
#define glReadnPixels om_glReadnPixels

int gl_load(void);
void gl_debug_output(void);
unsigned int gl_program(const char *, const char *, const char *);

#else

#include <SDL3/SDL_opengl.h>

/* GL 1.0 / 1.1's, loaded too (nothing linked against libGL: SDL finds the driver's) */
typedef void (APIENTRY *OM_GLBLENDFUNC)(GLenum, GLenum);
typedef void (APIENTRY *OM_GLDELETETEXTURES)(GLsizei, const GLuint *);
typedef void (APIENTRY *OM_GLCULLFACE)(GLenum);
typedef void (APIENTRY *OM_GLDEPTHFUNC)(GLenum);
typedef void (APIENTRY *OM_GLDEPTHMASK)(GLboolean);
typedef void (APIENTRY *OM_GLDEPTHRANGE)(GLdouble, GLdouble);
typedef void (APIENTRY *OM_GLDISABLE)(GLenum);
typedef void (APIENTRY *OM_GLDRAWARRAYS)(GLenum, GLint, GLsizei);
typedef void (APIENTRY *OM_GLENABLE)(GLenum);
typedef const GLubyte * (APIENTRY *OM_GLGETSTRING)(GLenum);
typedef void (APIENTRY *OM_GLPOLYGONOFFSET)(GLfloat, GLfloat);
typedef void (APIENTRY *OM_GLSTENCILFUNC)(GLenum, GLint, GLuint);
typedef void (APIENTRY *OM_GLSTENCILOP)(GLenum, GLenum, GLenum);
typedef void (APIENTRY *OM_GLVIEWPORT)(GLint, GLint, GLsizei, GLsizei);
typedef void (APIENTRY *OM_GLSCISSOR)(GLint, GLint, GLsizei, GLsizei);

/* every GL function used: X(type, name). The objects are made and changed by name, OpenGL 4.5 style
 * (direct state access): glCreate*, glNamed*, glTexture*, glVertexArray*, glProgramUniform*. */
#define GL_FUNCTIONS(X) \
    X(PFNGLCREATESHADERPROC, glCreateShader)                                   \
    X(PFNGLSHADERSOURCEPROC, glShaderSource)                                   \
    X(PFNGLCOMPILESHADERPROC, glCompileShader)                                 \
    X(PFNGLGETSHADERIVPROC, glGetShaderiv)                                     \
    X(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog)                           \
    X(PFNGLDELETESHADERPROC, glDeleteShader)                                   \
    X(PFNGLCREATEPROGRAMPROC, glCreateProgram)                                 \
    X(PFNGLATTACHSHADERPROC, glAttachShader)                                   \
    X(PFNGLDETACHSHADERPROC, glDetachShader)                                   \
    X(PFNGLLINKPROGRAMPROC, glLinkProgram)                                     \
    X(PFNGLGETPROGRAMIVPROC, glGetProgramiv)                                   \
    X(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog)                         \
    X(PFNGLUSEPROGRAMPROC, glUseProgram)                                       \
    X(PFNGLPROGRAMUNIFORM1IPROC, glProgramUniform1i)                           \
    X(PFNGLPROGRAMUNIFORM1FPROC, glProgramUniform1f)                           \
    X(PFNGLPROGRAMUNIFORM2FPROC, glProgramUniform2f)                           \
    X(PFNGLPROGRAMUNIFORM3FPROC, glProgramUniform3f)                           \
    X(PFNGLPROGRAMUNIFORM4FPROC, glProgramUniform4f)                           \
    X(PFNGLPROGRAMUNIFORMMATRIX4FVPROC, glProgramUniformMatrix4fv)             \
    X(PFNGLCREATEBUFFERSPROC, glCreateBuffers)                                 \
    X(PFNGLNAMEDBUFFERSTORAGEPROC, glNamedBufferStorage)                       \
    X(PFNGLNAMEDBUFFERDATAPROC, glNamedBufferData)                             \
    X(PFNGLDELETEBUFFERSPROC, glDeleteBuffers)                                 \
    X(PFNGLCREATEVERTEXARRAYSPROC, glCreateVertexArrays)                       \
    X(PFNGLENABLEVERTEXARRAYATTRIBPROC, glEnableVertexArrayAttrib)             \
    X(PFNGLVERTEXARRAYATTRIBFORMATPROC, glVertexArrayAttribFormat)             \
    X(PFNGLVERTEXARRAYATTRIBBINDINGPROC, glVertexArrayAttribBinding)           \
    X(PFNGLVERTEXARRAYVERTEXBUFFERPROC, glVertexArrayVertexBuffer)             \
    X(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray)                             \
    X(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays)                       \
    X(PFNGLCREATETEXTURESPROC, glCreateTextures)                               \
    X(PFNGLTEXTURESTORAGE2DPROC, glTextureStorage2D)                           \
    X(PFNGLTEXTURESUBIMAGE2DPROC, glTextureSubImage2D)                         \
    X(PFNGLTEXTUREPARAMETERIPROC, glTextureParameteri)                         \
    X(PFNGLTEXTUREPARAMETERFPROC, glTextureParameterf)                         \
    X(PFNGLBINDTEXTUREUNITPROC, glBindTextureUnit)                             \
    X(PFNGLGENERATETEXTUREMIPMAPPROC, glGenerateTextureMipmap)                 \
    X(PFNGLCREATESAMPLERSPROC, glCreateSamplers)                               \
    X(PFNGLSAMPLERPARAMETERIPROC, glSamplerParameteri)                         \
    X(PFNGLSAMPLERPARAMETERFPROC, glSamplerParameterf)                         \
    X(PFNGLBINDSAMPLERPROC, glBindSampler)                                     \
    X(PFNGLDELETESAMPLERSPROC, glDeleteSamplers)                               \
    X(PFNGLCREATEFRAMEBUFFERSPROC, glCreateFramebuffers)                       \
    X(PFNGLNAMEDFRAMEBUFFERTEXTUREPROC, glNamedFramebufferTexture)             \
    X(PFNGLNAMEDFRAMEBUFFERRENDERBUFFERPROC, glNamedFramebufferRenderbuffer)   \
    X(PFNGLCHECKNAMEDFRAMEBUFFERSTATUSPROC, glCheckNamedFramebufferStatus)     \
    X(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer)                             \
    X(PFNGLBLITNAMEDFRAMEBUFFERPROC, glBlitNamedFramebuffer)                   \
    X(PFNGLCOPYTEXTURESUBIMAGE2DPROC, glCopyTextureSubImage2D)                 \
    X(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers)                       \
    X(PFNGLNAMEDFRAMEBUFFERDRAWBUFFERPROC, glNamedFramebufferDrawBuffer)       \
    X(PFNGLCREATERENDERBUFFERSPROC, glCreateRenderbuffers)                     \
    X(PFNGLNAMEDRENDERBUFFERSTORAGEMULTISAMPLEPROC, glNamedRenderbufferStorageMultisample) \
    X(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers)                     \
    X(PFNGLCLEARNAMEDFRAMEBUFFERFVPROC, glClearNamedFramebufferfv)             \
    X(PFNGLCLEARNAMEDFRAMEBUFFERFIPROC, glClearNamedFramebufferfi)             \
    X(PFNGLCLEARBUFFERIVPROC, glClearBufferiv)                                 \
    X(PFNGLNAMEDBUFFERSUBDATAPROC, glNamedBufferSubData)                       \
    X(PFNGLCOPYIMAGESUBDATAPROC, glCopyImageSubData)                           \
    X(PFNGLREADNPIXELSPROC, glReadnPixels)                                     \
    X(PFNGLDEBUGMESSAGECALLBACKPROC, glDebugMessageCallback)                   \
    X(PFNGLBLENDFUNCIPROC, glBlendFunci) \
    X(PFNGLNAMEDFRAMEBUFFERDRAWBUFFERSPROC, glNamedFramebufferDrawBuffers) \
    X(PFNGLNAMEDFRAMEBUFFERREADBUFFERPROC, glNamedFramebufferReadBuffer) \
    X(PFNGLCOLORMASKIPROC, glColorMaski) \
    X(PFNGLENABLEIPROC, glEnablei) \
    X(PFNGLDISABLEIPROC, glDisablei) \
    X(PFNGLPROGRAMUNIFORM3FVPROC, glProgramUniform3fv) \
    X(PFNGLPROGRAMUNIFORM4FVPROC, glProgramUniform4fv) \
    X(PFNGLNAMEDFRAMEBUFFERTEXTURELAYERPROC, glNamedFramebufferTextureLayer) \
    X(PFNGLTEXTURESTORAGE3DPROC, glTextureStorage3D) \
    X(PFNGLPROGRAMUNIFORM1FVPROC, glProgramUniform1fv) \
    X(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation) \
    X(PFNGLBLENDEQUATIONPROC, glBlendEquation) \
    X(PFNGLBLENDCOLORPROC, glBlendColor) \
    X(OM_GLCULLFACE, glCullFace) \
    X(OM_GLBLENDFUNC, glBlendFunc) \
    X(OM_GLDELETETEXTURES, glDeleteTextures) \
    X(OM_GLDEPTHFUNC, glDepthFunc) \
    X(OM_GLDEPTHMASK, glDepthMask) \
    X(OM_GLDEPTHRANGE, glDepthRange) \
    X(OM_GLDISABLE, glDisable) \
    X(OM_GLDRAWARRAYS, glDrawArrays) \
    X(OM_GLENABLE, glEnable) \
    X(OM_GLGETSTRING, glGetString) \
    X(OM_GLPOLYGONOFFSET, glPolygonOffset) \
    X(OM_GLSTENCILFUNC, glStencilFunc) \
    X(OM_GLSTENCILOP, glStencilOp) \
    X(OM_GLVIEWPORT, glViewport) \
    X(OM_GLSCISSOR, glScissor)

#define GL_DECLARE(type, name) extern type p_##name;
GL_FUNCTIONS(GL_DECLARE)
#undef GL_DECLARE

#define glBlendFunc p_glBlendFunc
#define glDeleteTextures p_glDeleteTextures
#define glDepthFunc p_glDepthFunc
#define glDepthMask p_glDepthMask
#define glDepthRange p_glDepthRange
#define glDisable p_glDisable
#define glDrawArrays p_glDrawArrays
#define glEnable p_glEnable
#define glGetString p_glGetString
#define glPolygonOffset p_glPolygonOffset
#define glStencilFunc p_glStencilFunc
#define glStencilOp p_glStencilOp
#define glViewport p_glViewport
#define glScissor p_glScissor
#define glGetUniformLocation p_glGetUniformLocation
#define glBlendEquation p_glBlendEquation
#define glBlendColor p_glBlendColor
#define glCullFace p_glCullFace
#define glCreateShader p_glCreateShader
#define glShaderSource p_glShaderSource
#define glCompileShader p_glCompileShader
#define glGetShaderiv p_glGetShaderiv
#define glGetShaderInfoLog p_glGetShaderInfoLog
#define glDeleteShader p_glDeleteShader
#define glCreateProgram p_glCreateProgram
#define glAttachShader p_glAttachShader
#define glDetachShader p_glDetachShader
#define glLinkProgram p_glLinkProgram
#define glGetProgramiv p_glGetProgramiv
#define glGetProgramInfoLog p_glGetProgramInfoLog
#define glUseProgram p_glUseProgram
#define glProgramUniform1i p_glProgramUniform1i
#define glProgramUniform1f p_glProgramUniform1f
#define glProgramUniform2f p_glProgramUniform2f
#define glProgramUniform3f p_glProgramUniform3f
#define glProgramUniform4f p_glProgramUniform4f
#define glProgramUniformMatrix4fv p_glProgramUniformMatrix4fv
#define glCreateBuffers p_glCreateBuffers
#define glNamedBufferStorage p_glNamedBufferStorage
#define glNamedBufferData p_glNamedBufferData
#define glDeleteBuffers p_glDeleteBuffers
#define glCreateVertexArrays p_glCreateVertexArrays
#define glEnableVertexArrayAttrib p_glEnableVertexArrayAttrib
#define glVertexArrayAttribFormat p_glVertexArrayAttribFormat
#define glVertexArrayAttribBinding p_glVertexArrayAttribBinding
#define glVertexArrayVertexBuffer p_glVertexArrayVertexBuffer
#define glBindVertexArray p_glBindVertexArray
#define glDeleteVertexArrays p_glDeleteVertexArrays
#define glCreateTextures p_glCreateTextures
#define glTextureStorage2D p_glTextureStorage2D
#define glTextureSubImage2D p_glTextureSubImage2D
#define glTextureParameteri p_glTextureParameteri
#define glTextureParameterf p_glTextureParameterf
#define glBindTextureUnit p_glBindTextureUnit
#define glGenerateTextureMipmap p_glGenerateTextureMipmap
#define glCreateSamplers p_glCreateSamplers
#define glSamplerParameteri p_glSamplerParameteri
#define glSamplerParameterf p_glSamplerParameterf
#define glBindSampler p_glBindSampler
#define glDeleteSamplers p_glDeleteSamplers
#define glCreateFramebuffers p_glCreateFramebuffers
#define glNamedFramebufferTexture p_glNamedFramebufferTexture
#define glNamedFramebufferRenderbuffer p_glNamedFramebufferRenderbuffer
#define glCheckNamedFramebufferStatus p_glCheckNamedFramebufferStatus
#define glBindFramebuffer p_glBindFramebuffer
#define glBlitNamedFramebuffer p_glBlitNamedFramebuffer
#define glCopyTextureSubImage2D p_glCopyTextureSubImage2D
#define glDeleteFramebuffers p_glDeleteFramebuffers
#define glNamedFramebufferDrawBuffer p_glNamedFramebufferDrawBuffer
#define glCreateRenderbuffers p_glCreateRenderbuffers
#define glNamedRenderbufferStorageMultisample p_glNamedRenderbufferStorageMultisample
#define glDeleteRenderbuffers p_glDeleteRenderbuffers
#define glClearNamedFramebufferfv p_glClearNamedFramebufferfv
#define glClearNamedFramebufferfi p_glClearNamedFramebufferfi
#define glClearBufferiv p_glClearBufferiv
#define glNamedBufferSubData p_glNamedBufferSubData
#define glCopyImageSubData p_glCopyImageSubData
#define glReadnPixels p_glReadnPixels
#define glDebugMessageCallback p_glDebugMessageCallback
#define glBlendFunci p_glBlendFunci
#define glNamedFramebufferDrawBuffers p_glNamedFramebufferDrawBuffers
#define glNamedFramebufferReadBuffer p_glNamedFramebufferReadBuffer
#define glColorMaski p_glColorMaski
#define glEnablei p_glEnablei
#define glDisablei p_glDisablei
#define glProgramUniform3fv p_glProgramUniform3fv
#define glProgramUniform4fv p_glProgramUniform4fv
#define glNamedFramebufferTextureLayer p_glNamedFramebufferTextureLayer
#define glTextureStorage3D p_glTextureStorage3D
#define glProgramUniform1fv p_glProgramUniform1fv

/* load the pointers (a GL context must be current); 0 if one is missing */
int gl_load(void);
/* print the driver's errors and warnings (GL debug output) to stderr */
void gl_debug_output(void);
/* a program from vertex and fragment shader sources (errors printed); 0 on failure */
unsigned int gl_program(const char *vs, const char *fs, const char *name);

#endif /* !__EMSCRIPTEN__ */
#endif
