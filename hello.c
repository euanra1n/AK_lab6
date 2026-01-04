#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>
#include <linux/errno.h>
#include <linux/bug.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Dan");
MODULE_DESCRIPTION("Lab6 based on Lab4: BUG_ON + kmalloc-fail simulation + list + ktime");
MODULE_VERSION("1.0");

static unsigned int repeat = 1;
module_param(repeat, uint, 0444);
MODULE_PARM_DESC(repeat, "Print count: 1-4 normal, 0 or 5-10 warning, >10 BUG");

struct hello_event {
  struct list_head list;
  ktime_t time;
};

static LIST_HEAD(event_list);

static unsigned int alloc_idx;

static int __init hello_init(void)
{
  unsigned int i;

  BUG_ON(repeat > 10);

  if (repeat == 0 || (repeat >= 5 && repeat <= 10))
    pr_warn("repeat=%u unusual (0 or 5..10), continuing\n", repeat);

  for (i = 0; i < repeat; i++) {
    struct hello_event *ev;

    ev = kmalloc(sizeof(*ev), GFP_KERNEL);

    alloc_idx++;
    if (alloc_idx == 5)
      ev = NULL;

    BUG_ON(!ev);

    ev->time = ktime_get();
    list_add_tail(&ev->list, &event_list);

    pr_info("Hello, world!\n");
  }

  pr_info("hello: loaded (repeat=%u)\n", repeat);
  return 0;
}

static void __exit hello_exit(void)
{
  struct hello_event *ev, *tmp;

  list_for_each_entry_safe(ev, tmp, &event_list, list) {
    pr_info("event time: %lld ns\n", (long long)ktime_to_ns(ev->time));
    list_del(&ev->list);
    kfree(ev);
  }

  pr_info("Goodbye, world!\n");
}

module_init(hello_init);
module_exit(hello_exit);
