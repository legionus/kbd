#include "config.h"

#include <errno.h>
#include <linux/kd.h>
#include <linux/keyboard.h>
#include <string.h>

#include "contextP.h"

#define KT_CSI_TYPE 15

static const char *const feature_names[LK_FEATURE_COUNT] = {
	[LK_FEATURE_KT_CSI] = "KT_CSI",
};

static enum lk_feature_status
check_kt_csi(struct lk_ctx *ctx, int console_fd)
{
	struct kbentry orig  = { .kb_table = 0, .kb_index = 0 };
	struct kbentry probe = { .kb_table = 0, .kb_index = 0 };
	int kbd_mode;
	int cleanup_errno;
	int probe_errno;

	if (lk_ioctl_ptr(ctx, console_fd, KDGKBMODE, &kbd_mode))
		return LK_FEATURE_UNAVAILABLE;

	if (lk_ioctl_ptr(ctx, console_fd, KDGKBENT, &orig))
		return LK_FEATURE_UNAVAILABLE;

	if (orig.kb_value == K_ALLOCATED || orig.kb_value == K_NOSUCHMAP)
		orig.kb_value = K_HOLE;

	/*
	 * Old kernels accept unknown action types in Unicode mode. Switch to
	 * K_XLATE so KDSKBENT validates KT_CSI against the handler table.
	 */
	if (kbd_mode != K_XLATE &&
	    lk_ioctl_int(ctx, console_fd, KDSKBMODE, K_XLATE))
		return LK_FEATURE_UNAVAILABLE;

	probe.kb_value = K(KT_CSI_TYPE, 0);
	if (lk_ioctl_ptr(ctx, console_fd, KDSKBENT, &probe))
		probe_errno = errno;
	else
		probe_errno = 0;

	if (kbd_mode != K_XLATE &&
	    lk_ioctl_int(ctx, console_fd, KDSKBMODE, kbd_mode))
		return LK_FEATURE_UNAVAILABLE;

	/*
	 * Always restore entry 0 of table 0 (on m68k and powerpc, keycode 0
	 * writes to plain_map[0] rather than returning early after validation).
	 */
	if (lk_ioctl_ptr(ctx, console_fd, KDSKBENT, &orig))
		cleanup_errno = errno;
	else
		cleanup_errno = 0;

	if (cleanup_errno) {
		errno = cleanup_errno;
		return LK_FEATURE_UNAVAILABLE;
	}

	if (!probe_errno)
		return LK_FEATURE_SUPPORTED;
	if (probe_errno == EINVAL)
		return LK_FEATURE_UNSUPPORTED;

	errno = probe_errno;
	return LK_FEATURE_UNAVAILABLE;
}

int lk_check_features(struct lk_ctx *ctx, int console_fd)
{
	for (int feature = 0; feature < LK_FEATURE_COUNT; feature++) {
		if (ctx->features[feature] != LK_FEATURE_UNCHECKED)
			continue;

		switch ((enum lk_feature) feature) {
			case LK_FEATURE_KT_CSI:
				ctx->features[feature] = check_kt_csi(ctx, console_fd);
				break;
			case LK_FEATURE_COUNT:
				break;
		}

		if (ctx->features[feature] == LK_FEATURE_UNAVAILABLE)
			return -1;
	}

	return 0;
}

enum lk_feature_status
lk_get_feature_status(const struct lk_ctx *ctx, enum lk_feature feature)
{
	if (feature < 0 || feature >= LK_FEATURE_COUNT)
		return LK_FEATURE_UNAVAILABLE;

	return ctx->features[feature];
}

int lk_set_feature_status(struct lk_ctx *ctx, enum lk_feature feature, enum lk_feature_status status)
{
	if (feature < 0 || feature >= LK_FEATURE_COUNT) {
		errno = EINVAL;
		return -1;
	}

	switch (status) {
		case LK_FEATURE_UNCHECKED:
		case LK_FEATURE_SUPPORTED:
		case LK_FEATURE_UNSUPPORTED:
		case LK_FEATURE_UNAVAILABLE:
			ctx->features[feature] = status;
			return 0;
		default:
			errno = EINVAL;
			return -1;
	}
}

enum lk_feature
lk_feature_from_name(const char *name)
{
	for (int feature = 0; feature < LK_FEATURE_COUNT; feature++) {
		if (!strcmp(name, feature_names[feature]))
			return feature;
	}

	return LK_FEATURE_COUNT;
}

const char *
lk_feature_name(enum lk_feature feature)
{
	if (feature < 0 || feature >= LK_FEATURE_COUNT)
		return NULL;

	return feature_names[feature];
}
