#include <linux/init.h>
#include <linux/module.h>
#include <linux/cdev.h>

extern void Enigma_Process(const char* input, char* output);

#define DEVICE_NAME "enigma"
#define BUFFER_SIZE 1024

static char buffer[BUFFER_SIZE];
static size_t data_size = 0;

static dev_t dev_number;
static struct cdev cdev;
static struct class* enigma_class = NULL;
static struct device* enigma_device = NULL;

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
	char* input = NULL;
	char* output = NULL;
	size_t in_len, out_len;
	ssize_t ret = -ENOMEM;

	*offset = 0;

	if (count > BUFFER_SIZE - 2) {
		count = BUFFER_SIZE - 2;
	}

	input = kmalloc(count + 1, GFP_KERNEL);
	output = kmalloc(BUFFER_SIZE, GFP_KERNEL);
	if (!input || !output) {
		goto out;
	}

	if (copy_from_user(input, user_buffer, count)) {
		ret = -EFAULT;
		goto out;
	}
	input[count] = '\0';
	in_len = count;

	memset(output, 0, BUFFER_SIZE);
	Enigma_Process(input, output);

	out_len = strnlen(output, BUFFER_SIZE - 2);

	memcpy(buffer, output, out_len);
	buffer[out_len++] = '\n';
	buffer[out_len]   = '\0';
	data_size         = out_len;

	ret = in_len;

out:
	kfree(output);
	kfree(input);
	return ret;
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
	int ret;

	ret = alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME); 
	if (ret < 0) {
		pr_err("Failed to allocate character device region\n");
		return ret;
	}

	cdev_init(&cdev, &fops);
	cdev.owner = THIS_MODULE;

	ret = cdev_add(&cdev, dev_number, 1);
	if (ret < 0) {
		pr_err("Failed to add character device\n");
		unregister_chrdev_region(dev_number, 1);
		return ret;
	}

	enigma_class = class_create(DEVICE_NAME);
	if (IS_ERR(enigma_class)) {
		pr_err("Failed to create device class\n");
		cdev_del(&cdev);
		unregister_chrdev_region(dev_number, 1);
		return PTR_ERR(enigma_class);
	}

	enigma_device = device_create(enigma_class, NULL, dev_number, NULL, DEVICE_NAME);
	if (IS_ERR(enigma_device)) {
		pr_err("Failed to create device node\n");
		class_destroy(enigma_class);
		cdev_del(&cdev);
		unregister_chrdev_region(dev_number, 1);
		return PTR_ERR(enigma_device);
	}

	pr_info("%s: Device registered with major %d, minor %d\n", DEVICE_NAME, MAJOR(dev_number), MINOR(dev_number));
	return 0;
}

static void __exit ekd_exit(void) {
	device_destroy(enigma_class, dev_number);
	class_destroy(enigma_class);

	cdev_del(&cdev);
	unregister_chrdev_region(dev_number, 1);

	pr_info("%s: Device unregistered\n", DEVICE_NAME);
}

module_init(ekd_init);
module_exit(ekd_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Klahr");
MODULE_DESCRIPTION("Enigma Character Device Driver");
