/*
 * OpenGL Font Support Definitions from Chapter 7.
 *
 * Written by Michael Sweet.
 */

#ifndef _FONT_H_
#  define _FONT_H_

#include "stdafx.h"

/*
 * Include necessary headers.
 */

#  include <windows.h>
#  include <GL/gl.h>



/*
 * Font data structure...
 */

typedef struct
    {
    GLuint base;        /* Display list number of first character */
    int    widths[256]; /* Width of each character in pixels */
    int    height;      /* Height of characters */
    } _GLFONT;


/*
 * Prototypes...
 */

DRAW_EXPORT _GLFONT	*FontCreate(HDC hdc, const char *typeface, int height,
		            int weight, DWORD italic);
DRAW_EXPORT void	FontDestroy(_GLFONT *font);
DRAW_EXPORT void	FontPrintf(_GLFONT *font, int align, const char *format, ...);
DRAW_EXPORT void	FontPuts(_GLFONT *font, const char *s);

#endif /* !_FONT_H_ */
