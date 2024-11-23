#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>
#include "enigma.h"

#define DEVICE_NAME "enigma"
#define BUFFER_SIZE 4096

extern void Enigma_Test(void);

static char buffer[BUFFER_SIZE];
static size_t data_size = 0;

static dev_t dev_number;
static struct cdev cdev;

static ssize_t read(struct file* file, char __user* user_buffer, size_t count, loff_t* offset) {
	if (*offset >= data_size) {
		return 0;
	}

	if (count > data_size - *offset) {
		count = data_size - *offset;
	}

	if (copy_to_user(user_buffer, buffer + *offset, count)) {
		return -EFAULT;
	}

	*offset += count;
	return count;
}

static ssize_t write(struct file* file, const char __user* user_buffer, size_t count, loff_t* offset) {
	if (count > BUFFER_SIZE) {
		count = BUFFER_SIZE;
	}

	if (copy_from_user(buffer, user_buffer, count)) {
		return -EFAULT;
	}

	Enigma_Process(buffer);

	data_size = count;
	return count;
}

static int open(struct inode* inode, struct file* file) {
	return 0;
}

static int release(struct inode* inode, struct file* file) {
	return 0;
}

static const struct file_operations fops = {
	.owner = THIS_MODULE,
	.read = read,
	.write = write,
	.open = open,
	.release = release,
};

static int __init ekd_init(void) {
	if (alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME) < 0) {
		pr_err("Failed to allocate character device region\n");
		return -1;
	}

	cdev_init(&cdev, &fops);
	if (cdev_add(&cdev, dev_number, 1) < 0) {
		pr_err("Failed to add character device\n");
		unregister_chrdev_region(dev_number, 1);
		return -1;
	}

	pr_info("%s: Device registered with major %d, minor %d\n", DEVICE_NAME, MAJOR(dev_number), MINOR(dev_number));
	return 0;
}

static void __exit ekd_exit(void) {
	cdev_del(&cdev);
	unregister_chrdev_region(dev_number, 1);
	pr_info("%s: Device unregistered\n", DEVICE_NAME);
}

module_init(ekd_init);
module_exit(ekd_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Klahr");
MODULE_DESCRIPTION("Enigma Character Device Driver");
