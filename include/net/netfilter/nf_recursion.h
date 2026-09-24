/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _NF_RECURSION_H_
#define _NF_RECURSION_H_

#include <linux/percpu.h>

#define NF_RECURSION_LIMIT	2

DECLARE_PER_CPU(u8, nf_xmit_skb_recursion);

/* All of these with bottom halves disabled. */
static inline bool nf_dev_xmit_recursion(void)
{
	return unlikely(__this_cpu_read(nf_xmit_skb_recursion) >
			NF_RECURSION_LIMIT);
}

static inline void nf_dev_xmit_recursion_inc(void)
{
	__this_cpu_inc(nf_xmit_skb_recursion);
}

static inline void nf_dev_xmit_recursion_dec(void)
{
	__this_cpu_dec(nf_xmit_skb_recursion);
}

#endif /* _NF_RECURSION_H_ */
