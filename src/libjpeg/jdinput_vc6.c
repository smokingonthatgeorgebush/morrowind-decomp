/*
 * jdinput_vc6.c
 *
 * The original Microsoft jpglib6a library contains the input-controller
 * reset/init pair compiled with Visual C++ 6.0's scheduler.  Build the same
 * IJG source a second time with VC6 and register only those two routines from
 * the VC6 object.
 *
 * This file is a build adapter, not a second implementation: it includes the
 * IJG source verbatim.  See docs/libjpeg.md.
 */
#include "jdinput.c"
