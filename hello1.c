// SPDX-License-Identifier: GPL-2.0
/*
 * hello1.c - Lab 5: exports print_hello() and keeps the list of print
 * events with the kernel time before and after each print.
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>

#include "hello1.h"

MODULE_AUTHOR("IO-44, 4407");
MODULE_DESCRIPTION("Lab 5: module that exports print_hello()");
MODULE_LICENSE("GPL");

struct hello_event {
	struct list_head list;
	ktime_t start;
	ktime_t end;
};

static LIST_HEAD(hello_list);

int print_hello(void)
{
	struct hello_event *ev;

	ev = kmalloc(sizeof(*ev), GFP_KERNEL);
	if (!ev)
		return -ENOMEM;

	ev->start = ktime_get();
	pr_info("Hello, world!\n");
	ev->end = ktime_get();
	list_add_tail(&ev->list, &hello_list);

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *ev, *tmp;

	list_for_each_entry_safe(ev, tmp, &hello_list, list) {
		pr_info("event at %lld ns, print took %lld ns\n",
			ktime_to_ns(ev->start),
			ktime_to_ns(ktime_sub(ev->end, ev->start)));
		list_del(&ev->list);
		kfree(ev);
	}
	pr_info("module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
