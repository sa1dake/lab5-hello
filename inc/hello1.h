/* SPDX-License-Identifier: GPL-2.0 */
/*
 * hello1.h - interface of the hello1 module (Lab 5).
 */

#ifndef HELLO1_H
#define HELLO1_H

/*
 * print_hello() - print "Hello, world!" once and remember the time
 * before and after the print in the hello1 event list.
 *
 * Return: 0 on success, -ENOMEM if the list element was not allocated.
 */
int print_hello(void);

#endif /* HELLO1_H */
