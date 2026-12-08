// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include "hello1.h"

struct hello_event {
	struct list_head list;
	ktime_t start_time;
	ktime_t end_time;
};

static LIST_HEAD(hello_list);

int print_hello(void)
{
	struct hello_event *item;

	item = kmalloc(sizeof(*item), GFP_KERNEL);
	if (!item) {
		pr_err("hello1: failed to allocate memory\n");
		return -ENOMEM;
	}

	item->start_time = ktime_get();
	pr_info("Hello, world!\n");
	item->end_time = ktime_get();

	list_add_tail(&item->list, &hello_list);
	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *item, *tmp;
	ktime_t delta;

	list_for_each_entry_safe(item, tmp, &hello_list, list) {
		delta = ktime_sub(item->end_time, item->start_time);
		pr_info("hello1: print duration = %lld ns\n",
			ktime_to_ns(delta));
		list_del(&item->list);
		kfree(item);
	}
	pr_info("hello1: module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);

MODULE_AUTHOR("Tirskyi Danylo");
MODULE_DESCRIPTION("Lab 5: hello1 module exporting print_hello with timing");
MODULE_LICENSE("GPL");
