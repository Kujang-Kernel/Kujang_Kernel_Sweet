#ifndef __KSU_H_APK_V2_SIGN
#define __KSU_H_APK_V2_SIGN

#include <linux/types.h>
#include <linux/compiler.h>

struct apk_sign_match {
	int index;
	bool trusted;
	bool preset;
	bool dynamic;
	u32 size;
	char hash[65];
	const char *name;
};

enum ksu_manager_type {
	KSU_MANAGER_UNKNOWN = 0,
	KSU_MANAGER_KSUN,
	KSU_MANAGER_BKSU,
	KSU_MANAGER_KAZESU,
	KSU_MANAGER_FINASU,
	KSU_MANAGER_SUKISU,
	KSU_MANAGER_XXSU,
};

bool is_manager_apk(char *path);
bool match_apk_signature(char *path, struct apk_sign_match *match);
enum ksu_manager_type ksu_detect_manager_apk(char *path);
void ksu_set_manager_type(enum ksu_manager_type type);
enum ksu_manager_type ksu_get_manager_type(void);
u32 ksu_get_manager_version(void);
const char *ksu_get_manager_version_tag(void);
const char *ksu_get_manager_version_full(void);
int get_pkg_from_apk_dir_path(char *pkg, const char *path);

#endif
