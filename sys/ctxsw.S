/* ctxsw.s - ctxsw */

/* Stub context switch implementation retained for this tree. */
	
		.text
		.globl	ctxsw
aglobal:	.word	0

/*------------------------------------------------------------------------
 * ctxsw -  call is ctxsw(&oldsp, &oldmask, &newsp, &newmask)
 *------------------------------------------------------------------------
 */
ctxsw:

	/*----------------------------------------------------------------
	 *
	 * This source file is intentionally a placeholder.
	 *
	 * The build links against the checked-in object in compile/ctxsw.o,
	 * so accidental edits to this file do not affect the boot image
	 * unless the object is rebuilt on purpose.
	 *
	 * If this file gets a newer timestamp than compile/ctxsw.o,
	 * refresh the object timestamp to keep the placeholder from
	 * replacing the known-good implementation.
	 *
	 *----------------------------------------------------------------
	 */
		
	ret
