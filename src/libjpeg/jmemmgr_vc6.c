/*
 * jmemmgr_vc6.c
 *
 * The original Microsoft jpglib6a library contains two jmemmgr request
 * routines that were compiled with Visual C++ 6.0's scheduler: the source
 * order of the NULL stores is preserved and the compiler emits
 * `and [mem],0` instead of VC7.1's `mov [mem],0`.  Both forms are present in
 * the shipped object, so build the same original source a second time with
 * VC6 and register only those two routines from the VC6 object.
 *
 * This file is a build adapter, not a second implementation: it includes the
 * IJG source verbatim.  See docs/libjpeg.md.
 */
#include "jmemmgr.c"
