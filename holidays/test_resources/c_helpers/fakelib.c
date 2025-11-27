/*
 * time
 * sleep
 * uname
 * gethostname
 * chmod
 * chown
 * mkdir
 * rename
 * symlink
 *
 *
 * gcc -Wall -shared -fPIC fakelib.c -o fakelib.so -ldl
 *
 * "-ldl" should be located in the end of line
 */

#define _GNU_SOURCE

#include <string.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <errno.h>
#include <dlfcn.h>
#include <stdio.h>

time_t (*orig_time)(time_t *tloc);
unsigned int (*orig_sleep)(unsigned int seconds);
int (*orig_uname)(struct utsname *buf);
int (*orig_gethostname)(char *name, size_t len);
int (*orig_chmod)(const char *path, mode_t mode);
int (*orig_chown)(const char *path, uid_t owner, gid_t group);
int (*orig_mkdir)(const char *path, mode_t mode);
int (*orig_rename)(const char *oldpath, const char *newpath);
int (*orig_symlink)(const char *target, const char *linkpath);

time_t time(time_t *tloc) {
    const char *env_time = getenv("fake_time"); // e.g.: 7955114522 (2222-02-02 02:02:02 AM GMT+0)

    if(!orig_time) orig_time = dlsym(RTLD_NEXT, "time");

    unsigned long ret = orig_time(tloc);

    if (env_time != NULL) {
        ret = atol(env_time);
    }

    return (time_t) ret;
}

unsigned int sleep(unsigned int seconds) {
    const char *env_sleep = getenv("fake_sleep");

    if (env_sleep != NULL) {
        seconds = atoi(env_sleep);
    }

    if(!orig_sleep) orig_sleep = dlsym(RTLD_NEXT, "sleep");
    return orig_sleep(seconds);
}

int uname(struct utsname *buf) {
    const char *env_sys = getenv("fake_uname_sysname");  // os
    const char *env_node = getenv("fake_uname_nodename");  // hostname

    if(!orig_uname) orig_uname = dlsym(RTLD_NEXT, "uname");
    int ret = orig_uname(buf);

    if (env_sys != NULL) {
        strcpy(buf->sysname, env_sys);
    }
    if (env_node != NULL) {
        strcpy(buf->nodename, env_node);
    }
    return ret;
}

int gethostname(char *name, size_t len) {
    char *fake_hostname = getenv("fake_hostname");

    if (fake_hostname != NULL) {
        strcpy(name, fake_hostname);
        return 0;
    } else {
        // fallback
        if (!orig_gethostname) orig_gethostname = dlsym(RTLD_NEXT, "gethostname");
        return orig_gethostname(name, len);
    }
}

int chmod(const char *path, mode_t mode) {
    char *env_path = getenv("fake_chmod_path");
    char *env_retcode = getenv("fake_chmod_retcode");
    char *env_errno = getenv("fake_chmod_errno");
    int eno = 0;

    if (env_errno != NULL) {
        eno = atoi(env_errno);
    }

    if (env_retcode != NULL) {
        int ret = atoi(env_retcode);
        errno = eno;
        return ret;
    }

    // particular path
    if (env_path != NULL) {
        if ( (strstr(path, env_path) != NULL) && (eno != 0) ) {
            errno = eno;
            return -1;
        }
    } else {
        // any path
        if (eno != 0) {
            errno = eno;
            return -1;
        }
    }

    // fallback, call original func
    if(!orig_chmod) orig_chmod = dlsym(RTLD_NEXT, "chmod");
    return orig_chmod(path, mode);
}

int chown(const char *path, uid_t owner, gid_t group) {
    char *env_path = getenv("fake_chown_path");
    char *env_retcode = getenv("fake_chown_retcode");
    char *env_errno = getenv("fake_chown_errno");
    int eno = 0;

    if (env_errno != NULL) {
        eno = atoi(env_errno);
    }

    if (env_retcode != NULL) {
        int ret = atoi(env_retcode);
        errno = eno;
        return ret;
    }

    // particular path
    if (env_path != NULL) {
        if ( (strstr(path, env_path) != NULL) && (eno != 0) ) {
            errno = eno;
            return -1;
        }
    } else {
        // any path
        if (eno != 0) {
            errno = eno;
            return -1;
        }
    }

    // fallback, call original func
    if(!orig_chown) orig_chown = dlsym(RTLD_NEXT, "chown");
    return orig_chown(path, owner, group);
}

int mkdir(const char *path, mode_t mode) {
    char *env_path = getenv("fake_mkdir_path");
    char *env_retcode = getenv("fake_mkdir_retcode");
    char *env_errno = getenv("fake_mkdir_errno");
    int eno = 0;

    if (env_errno != NULL) {
        eno = atoi(env_errno);
    }

    if (env_retcode != NULL) {
        int ret = atoi(env_retcode);
        errno = eno;
        return ret;
    }

    // particular path
    if (env_path != NULL) {
        if ( (strstr(path, env_path) != NULL) && (eno != 0) ) {
            errno = eno;
            return -1;
        }
    } else {
        // any path
        if (eno != 0) {
            errno = eno;
            return -1;
        }
    }

    // fallback, call original func
    if(!orig_mkdir) orig_mkdir = dlsym(RTLD_NEXT, "mkdir");
    return orig_mkdir(path, mode);
}

int rename(const char *oldpath, const char *newpath) {
    char *env_path = getenv("fake_rename_path");
    char *env_retcode = getenv("fake_rename_retcode");
    char *env_errno = getenv("fake_rename_errno");
    int eno = 0;

    if (env_errno != NULL) {
        eno = atoi(env_errno);
    }

    if (env_retcode != NULL) {
        int ret = atoi(env_retcode);
        errno = eno;
        return ret;
    }

    // particular path
    if (env_path != NULL) {
        if ( (strstr(oldpath, env_path) != NULL) && (eno != 0) ) {
            errno = eno;
            return -1;
        }
    } else {
        // any path
        if (eno != 0) {
            errno = eno;
            return -1;
        }
    }
    // fallback, call original func
    if(!orig_rename) orig_rename = dlsym(RTLD_NEXT, "rename");
    return orig_rename(oldpath, newpath);
}

int symlink(const char *target, const char *linkpath) {
    char *env_path = getenv("fake_symlink_path");
    char *env_retcode = getenv("fake_symlink_retcode");
    char *env_errno = getenv("fake_symlink_errno");
    int eno = 0;

    if (env_errno != NULL) {
        eno = atoi(env_errno);
    }

    if (env_retcode != NULL) {
        int ret = atoi(env_retcode);
        errno = eno;
        return ret;
    }

    // particular path
    if (env_path != NULL) {
        if ( (strstr(target, env_path) != NULL) && (eno != 0) ) {
            errno = eno;
            return -1;
        }
    } else {
        // any path
        if (eno != 0) {
            errno = eno;
            return -1;
        }
    }
    // fallback, call original func
    if(!orig_symlink) orig_symlink = dlsym(RTLD_NEXT, "symlink");
    return orig_symlink(target, linkpath);
}