/* SPDX-License-Identifier: GPL-2.0 */
/*
 * The driver follows linux-6.6.y.  This maps the interfaces it uses to the
 * ones of Linux 4.19.
 */
#ifndef _LINUX_NTFS3_COMPAT_H
#define _LINUX_NTFS3_COMPAT_H

#include <linux/bio.h>
#include <linux/blkdev.h>
#include <linux/buffer_head.h>
#include <linux/fs.h>
#include <linux/iversion.h>
#include <linux/highmem.h>
#include <linux/mm.h>
#include <linux/mm_inline.h>
#include <linux/pagemap.h>
#include <linux/random.h>
#include <linux/uio.h>
#include <linux/version.h>

#ifndef fallthrough
#define fallthrough do {} while (0)
#endif

#ifndef static_assert
#define static_assert(expr, ...) __static_assert(expr, ##__VA_ARGS__, #expr)
#define __static_assert(expr, msg, ...) _Static_assert(expr, msg)
#endif

#define BIO_MAX_VECS	BIO_MAX_PAGES

static inline struct timespec64 inode_get_ctime(const struct inode *inode)
{
	return inode->i_ctime;
}

static inline struct timespec64 inode_set_ctime_to_ts(struct inode *inode,
						      struct timespec64 ts)
{
	inode->i_ctime = ts;
	return ts;
}

static inline struct timespec64 inode_set_ctime_current(struct inode *inode)
{
	return inode_set_ctime_to_ts(inode, current_time(inode));
}

/* returns 0 when it read the block, 1 when the block was uptodate */
static inline int ntfs_bh_read(struct buffer_head *bh)
{
	if (bh_uptodate_or_lock(bh))
		return 1;
	return bh_submit_read(bh);
}
#define bh_read(bh, op_flags)	ntfs_bh_read(bh)

static inline unsigned int bdev_max_discard_sectors(struct block_device *bdev)
{
	struct request_queue *q = bdev_get_queue(bdev);

	return blk_queue_discard(q) ? q->limits.max_discard_sectors : 0;
}

static inline unsigned int bdev_discard_granularity(struct block_device *bdev)
{
	return bdev_get_queue(bdev)->limits.discard_granularity;
}

static inline loff_t bdev_nr_bytes(struct block_device *bdev)
{
	return i_size_read(bdev->bd_inode);
}

/* GFP_NOFS allocations from fs_bio_set do not fail, but its size is limited */
static inline struct bio *ntfs_bio_alloc(struct block_device *bdev,
					 unsigned int nr_vecs, unsigned int op,
					 gfp_t gfp)
{
	struct bio *bio = bio_alloc(gfp, min_t(unsigned int, nr_vecs,
					       BIO_MAX_PAGES));

	bio_set_dev(bio, bdev);
	bio_set_op_attrs(bio, op, 0);
	return bio;
}

static inline size_t copy_page_from_iter_atomic(struct page *page,
						unsigned int offset,
						size_t bytes,
						struct iov_iter *i)
{
	size_t copied;

	pagefault_disable();
	copied = iov_iter_copy_from_user_atomic(page, i, offset, bytes);
	pagefault_enable();
	iov_iter_advance(i, copied);
	return copied;
}

static inline size_t fault_in_iov_iter_readable(struct iov_iter *i,
						size_t bytes)
{
	return iov_iter_fault_in_readable(i, bytes) ? bytes : 0;
}

static inline void simple_rename_timestamp(struct inode *old_dir,
					   struct dentry *old_dentry,
					   struct inode *new_dir,
					   struct dentry *new_dentry)
{
	struct inode *newino = d_inode(new_dentry);

	old_dir->i_mtime = inode_set_ctime_current(old_dir);
	if (new_dir != old_dir)
		new_dir->i_mtime = inode_set_ctime_current(new_dir);
	inode_set_ctime_current(d_inode(old_dentry));
	if (newino)
		inode_set_ctime_current(newino);
}

#endif /* _LINUX_NTFS3_COMPAT_H */
