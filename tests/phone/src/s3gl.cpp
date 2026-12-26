#include <e32std.h>
#include <e32base.h>
#include <w32std.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include "log.h"

static const char KVs[] = "attribute vec2 p; uniform float a; void main() { float c = cos(a), s = sin(a);"
  " gl_Position = vec4(p.x*c - p.y*s, p.x*s + p.y*c, 0.0, 1.0); }";
static const char KFs[] = "precision mediump float; uniform vec4 col; void main() { gl_FragColor = col; }";

static GLuint Shader(GLenum aType, const char* aText)
{
  GLuint s = glCreateShader(aType);
  glShaderSource(s, 1, &aText, NULL);
  glCompileShader(s);
  GLint ok = 0;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  Check(aType == GL_VERTEX_SHADER ? "gl vertex shader" : "gl fragment shader", ok);
  return s;
}

static void Draw(RWindow& aWin)
{
  EGLDisplay d = eglGetDisplay(EGL_DEFAULT_DISPLAY);
  Check("egl display", d != EGL_NO_DISPLAY && eglInitialize(d, NULL, NULL));
  eglBindAPI(EGL_OPENGL_ES_API);
  const EGLint attr[] = { EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
                          EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_NONE };
  EGLConfig cfg = 0;
  EGLint n = 0;
  Check("egl config", eglChooseConfig(d, attr, &cfg, 1, &n) && n > 0);
  EGLSurface surf = eglCreateWindowSurface(d, cfg, &aWin, NULL);
  const EGLint ca[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
  EGLContext ctx = eglCreateContext(d, cfg, EGL_NO_CONTEXT, ca);
  bool ok = surf != EGL_NO_SURFACE && ctx != EGL_NO_CONTEXT && eglMakeCurrent(d, surf, surf, ctx);
  Check("egl surface and context", ok);
  if (!ok)
    return;
  Log((const char*)glGetString(GL_RENDERER));
  Log((const char*)glGetString(GL_VERSION));
  TSize sz = aWin.Size();
  glViewport(0, 0, sz.iWidth, sz.iHeight);
  GLuint prog = glCreateProgram();
  glAttachShader(prog, Shader(GL_VERTEX_SHADER, KVs));
  glAttachShader(prog, Shader(GL_FRAGMENT_SHADER, KFs));
  glBindAttribLocation(prog, 0, "p");
  glLinkProgram(prog);
  GLint linked = 0;
  glGetProgramiv(prog, GL_LINK_STATUS, &linked);
  Check("gl program links", linked);
  glUseProgram(prog);
  const GLfloat tri[] = { -0.8f, -0.8f, 0.8f, -0.8f, 0.0f, 0.8f };
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, tri);
  glEnableVertexAttribArray(0);
  glUniform4f(glGetUniformLocation(prog, "col"), 1, 0.5f, 0, 1);
  GLint angle = glGetUniformLocation(prog, "a");
  TUint32 start = User::NTickCount();
  const TInt KFrames = 180;
  for (TInt i = 0; i < KFrames; ++i)
    {
      glClearColor(0, 0, 1, 1);
      glClear(GL_COLOR_BUFFER_BIT);
      glUniform1f(angle, i * 0.035f);
      glDrawArrays(GL_TRIANGLES, 0, 3);
      if (i == 0)
        {
          TUint8 in[4], out[4];
          glReadPixels(sz.iWidth / 2, sz.iHeight / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, in);
          glReadPixels(2, 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, out);
          Check("gl triangle colour", in[0] > 240 && in[1] > 110 && in[1] < 145 && in[2] < 15);
          Check("gl background colour", out[0] < 15 && out[2] > 240);
        }
      eglSwapBuffers(d, surf);
    }
  TBuf8<64> b;
  b.Format(_L8("gl frames per second: %d"), KFrames * 1000 / Max((TInt)(User::NTickCount() - start), 1));
  Log((const char*)b.PtrZ());
  Check("gl no errors", glGetError() == GL_NO_ERROR);
  eglMakeCurrent(d, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
  eglDestroyContext(d, ctx);
  eglDestroySurface(d, surf);
  eglTerminate(d);
}

static void RunL()
{
  RWsSession ws;
  User::LeaveIfError(ws.Connect());
  CWsScreenDevice* scr = new (ELeave) CWsScreenDevice(ws);
  User::LeaveIfError(scr->Construct());
  RWindowGroup g(ws);
  User::LeaveIfError(g.Construct(1));
  RWindow w(ws);
  User::LeaveIfError(w.Construct(g, 2));
  w.SetRequiredDisplayMode(EColor16MA);
  w.SetExtent(TPoint(0, 0), scr->SizeInPixels());
  w.Activate();
  w.Invalidate();
  w.BeginRedraw();
  w.EndRedraw();
  ws.Flush();
  Draw(w);
  w.Close();
  g.Close();
  delete scr;
  ws.Close();
}

TInt E32Main()
{
  CTrapCleanup* cleanup = CTrapCleanup::New();
  TRAPD(e, RunL());
  delete cleanup;
  return e ? e : Failures();
}
