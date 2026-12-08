// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include "hello1.h"

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to call print_hello() (default: 1)");

static int __init hello2_init(void)
{
	unsigned int i;
	int ret;

	if (count > 10) {
		pr_err("hello2: count=%u is greater than 10, aborting\n",
		       count);
		return -EINVAL;
	}

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello2: count=%u is 0 or between 5 and 10\n", count);

	for (i = 0; i < count; i++) {
		ret = print_hello();
		if (ret)
			return ret;
	}

	pr_info("hello2: module loaded\n");
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);

MODULE_AUTHOR("Tirskyi Danylo");
MODULE_DESCRIPTION("Lab 5: hello2 module calling exported print_hello");
MODULE_LICENSE("GPL");
