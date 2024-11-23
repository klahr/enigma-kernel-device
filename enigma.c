#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>

#define DEVICE_NAME "enigma"
#define BUFFER_SIZE 1024

static char enigma_buffer[BUFFER_SIZE];
static size_t data_size = 0;

static dev_t dev_number;
static struct cdev enigma_cdev;

static ssize_t enigma_read(struct file *file, char __user *user_buffer, size_t count, loff_t *offset) {
    if (*offset >= data_size)
        return 0;

    if (count > data_size - *offset)
        count = data_size - *offset;

    if (copy_to_user(user_buffer, enigma_buffer + *offset, count))
        return -EFAULT;

    *offset += count;
    return count;
}

static ssize_t enigma_write(struct file *file, const char __user *user_buffer, size_t count, loff_t *offset) {
    if (count > BUFFER_SIZE)
        count = BUFFER_SIZE;

    if (copy_from_user(enigma_buffer, user_buffer, count))
        return -EFAULT;

    data_size = count;
    return count;
}

static int enigma_open(struct inode *inode, struct file *file) {
    return 0; // Success
}

static int enigma_release(struct inode *inode, struct file *file) {
    return 0; // Success
}

static const struct file_operations enigma_fops = {
    .owner = THIS_MODULE,
    .read = enigma_read,
    .write = enigma_write,
    .open = enigma_open,
    .release = enigma_release,
};

static int __init enigma_init(void) {
    if (alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME) < 0) {
        pr_err("Failed to allocate character device region\n");
        return -1;
    }

    cdev_init(&enigma_cdev, &enigma_fops);
    if (cdev_add(&enigma_cdev, dev_number, 1) < 0) {
        pr_err("Failed to add character device\n");
        unregister_chrdev_region(dev_number, 1);
        return -1;
    }

    pr_info("%s: Device registered with major %d, minor %d\n", DEVICE_NAME, MAJOR(dev_number), MINOR(dev_number));
    return 0;
}

static void __exit enigma_exit(void) {
    cdev_del(&enigma_cdev);
    unregister_chrdev_region(dev_number, 1);
    pr_info("%s: Device unregistered\n", DEVICE_NAME);
}

module_init(enigma_init);
module_exit(enigma_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("Simple Linux Character Device Driver");
