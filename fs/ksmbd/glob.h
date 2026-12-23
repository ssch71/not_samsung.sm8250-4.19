/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 *   Copyright (C) 2016 Namjae Jeon <linkinjeon@kernel.org>
 *   Copyright (C) 2018 Samsung Electronics Co., Ltd.
 */

#ifndef __KSMBD_GLOB_H
#define __KSMBD_GLOB_H

#include <linux/ctype.h>

#include "unicode.h"
#include "vfs_cache.h"

#define KSMBD_VERSION	"3.5.4"

extern int ksmbd_debug_types;

#define KSMBD_DEBUG_SMB		BIT(0)
#define KSMBD_DEBUG_AUTH	BIT(1)
#define KSMBD_DEBUG_VFS		BIT(2)
#define KSMBD_DEBUG_OPLOCK      BIT(3)
#define KSMBD_DEBUG_IPC         BIT(4)
#define KSMBD_DEBUG_CONN        BIT(5)
#define KSMBD_DEBUG_RDMA        BIT(6)
#define KSMBD_DEBUG_ALL         (KSMBD_DEBUG_SMB | KSMBD_DEBUG_AUTH |	\
				KSMBD_DEBUG_VFS | KSMBD_DEBUG_OPLOCK |	\
				KSMBD_DEBUG_IPC | KSMBD_DEBUG_CONN |	\
				KSMBD_DEBUG_RDMA)

#ifdef pr_fmt
#undef pr_fmt
#endif

#ifdef SUBMOD_NAME
#define pr_fmt(fmt)	"ksmbd: " SUBMOD_NAME ": " fmt
#else
#define pr_fmt(fmt)	"ksmbd: " fmt
#endif

#define ksmbd_debug(type, fmt, ...)				\
	do {							\
		if (ksmbd_debug_types & KSMBD_DEBUG_##type)	\
			pr_debug(fmt, ##__VA_ARGS__);		\
	} while (0)

#define UNICODE_LEN(x)		((x) * 2)

#ifdef CONFIG_SMB_INSECURE_SERVER
/* ksmbd misc functions */
extern void ntstatus_to_dos(__le32 ntstatus, __u8 *eclass, __le16 *ecode);
#endif

#ifndef LOOKUP_NO_SYMLINKS
#define LOOKUP_NO_SYMLINKS 0
#endif

#define KSMBD_DEFAULT_GFP	GFP_KERNEL | __GFP_RETRY_MAYFAIL

#ifndef lockdep_assert_not_held
#ifdef CONFIG_LOCKDEP
#define lockdep_assert_not_held(l)					\
	WARN_ON_ONCE(debug_locks && lockdep_is_held(l))
#else
#define lockdep_assert_not_held(l)	do { (void)(l); } while (0)
#endif
#endif

/*
 * The first versions of xa_for_each() took other arguments, and their
 * xa_find_after() never returns for an index that needs the full height of
 * the tree, such as the address of a connection.
 */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 0, 0)
#define ksmbd_xa_for_each(xa, index, entry) xa_for_each(xa, index, entry)
#else
#define ksmbd_xa_for_each(xa, index, entry)				\
	for ((index) = 0,						\
	     (entry) = xa_find(xa, &(index), ULONG_MAX, XA_PRESENT);	\
	     (entry);							\
	     (entry) = ++(index) ?					\
		       xa_find(xa, &(index), ULONG_MAX, XA_PRESENT) : NULL)
#endif

#endif /* __KSMBD_GLOB_H */
