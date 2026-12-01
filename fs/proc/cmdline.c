// SPDX-License-Identifier: GPL-2.0
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/string.h>

/*
 * Tanix W2: the boot loader's environment puts androidboot.selinux=permissive
 * before the boot image's command line and restores it on every update, and
 * Android's init takes the first value. Show only the last one, so that the
 * boot image decides, as for kernel parameters.
 */
static bool w2_cmdline __ro_after_init;

static int cmdline_proc_show(struct seq_file *m, void *v)
{
	static const char key[] = "androidboot.selinux=";
	const char *start = saved_command_line, *p = start, *prev = NULL;

	if (w2_cmdline) {
		while ((p = strstr(p, key))) {
			if (p == saved_command_line || p[-1] == ' ') {
				if (prev) {
					seq_write(m, start, prev - start);
					start = strchr(prev, ' ') + 1;
				}
				prev = p;
			}
			p += sizeof(key) - 1;
		}
	}
	seq_puts(m, start);
	seq_putc(m, '\n');
	return 0;
}

static int __init proc_cmdline_init(void)
{
	struct device_node *root = of_find_node_by_path("/");

	w2_cmdline = of_property_match_string(root, "amlogic-dt-id",
					      "s4_s905w2_2g") >= 0;
	of_node_put(root);
	proc_create_single("cmdline", 0, NULL, cmdline_proc_show);
	return 0;
}
fs_initcall(proc_cmdline_init);
