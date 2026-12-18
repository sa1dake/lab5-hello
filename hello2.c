// SPDX-License-Identifier: GPL-2.0
/*
 * hello2.c - Lab 5: calls print_hello() from hello1 the number of
 * times given by the howmany parameter.
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>

#include "hello1.h"

MODULE_AUTHOR("IO-44, 4407");
MODULE_DESCRIPTION("Lab 5: module that uses print_hello() from hello1");
MODULE_LICENSE("GPL");

static uint howmany = 1;
module_param(howmany, uint, 0444);
MODULE_PARM_DESC(howmany, "How many times to call print_hello() (default 1, max 10)");

static int __init hello2_init(void)
{
	uint i;
	int ret;

	if (howmany > 10) {
		pr_err("howmany=%u is greater than 10, module not loaded\n",
		       howmany);
		return -EINVAL;
	}

	if (howmany == 0 || (howmany >= 5 && howmany <= 10))
		pr_warn("howmany=%u is 0 or in range 5..10, continuing\n",
			howmany);

	for (i = 0; i < howmany; i++) {
		ret = print_hello();
		if (ret) {
			pr_err("print_hello() failed: %d\n", ret);
			return ret;
		}
	}

	pr_info("module loaded, howmany=%u\n", howmany);
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
