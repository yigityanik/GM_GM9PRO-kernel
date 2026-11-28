/*
 * drivers/input/touchscreen/sec_ts/sec_ts_wake_gestures.c
 *
 *
 * Copyright (c) 2013, Dennis Rassmann <showp1984@gmail.com>
 * Copyright (c) 2013-18 Aaron Segaert <asegaert@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 */

#include "include/sec_ts.h"

/* Resources */
int dt2w_switch;
int dt2w_switch_temp;
bool dt2w_switch_changed;

static struct input_dev * sec_ts_dev;

/*
 * SYSFS stuff below here
 */
static ssize_t doubletap2wake_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	size_t count = 0;

	count += sprintf(buf, "%d\n", dt2w_switch);

	return count;
}

static ssize_t doubletap2wake_dump(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	struct sec_ts_data *ts = input_get_drvdata(sec_ts_dev);

	sscanf(buf, "%d ", &dt2w_switch_temp);
	if (dt2w_switch_temp < 0 || dt2w_switch_temp > 1)
		dt2w_switch_temp = 0;

	if (ts->screen_off)
		dt2w_switch_changed = true;
	else
		dt2w_switch = dt2w_switch_temp;

	return count;
}

static DEVICE_ATTR(doubletap2wake, (S_IWUSR|S_IRUGO),
	doubletap2wake_show, doubletap2wake_dump);

/*
 * INIT / EXIT stuff below here
 */
struct kobject *android_touch_kobj;
EXPORT_SYMBOL_GPL(android_touch_kobj);

int sec_ts_wake_gestures_init(struct sec_ts_data *ts)
{
	int rc = 0;
	dt2w_switch = 0;
	dt2w_switch_temp = 0;
	dt2w_switch_changed = false;
	sec_ts_dev = ts->input_dev;

	input_set_capability(sec_ts_dev, EV_KEY, KEY_WAKEUP);

	android_touch_kobj = kobject_create_and_add("android_touch", NULL) ;
	if (android_touch_kobj == NULL) {
		pr_warn("%s: android_touch_kobj create_and_add failed\n", __func__);
	}

	rc = sysfs_create_file(android_touch_kobj, &dev_attr_doubletap2wake.attr);
	if (rc) {
		pr_warn("%s: sysfs_create_file failed for doubletap2wake\n", __func__);
	}

	return 0;
}

int sec_ts_wake_gestures_exit(void)
{
	kobject_del(android_touch_kobj);
	return 0;
}
