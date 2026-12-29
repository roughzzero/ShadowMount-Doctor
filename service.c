/* ShadowMount+ Doctor service: scans the folders and answers the app on
 * 127.0.0.1 only. It never changes the folders it checks. */
#include <arpa/inet.h>
#include <dirent.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

#define PORT 8095
#define MAX_IDS 512
#define MAX_PROBLEMS 200
#define PER_PAGE 5
#define PATHLEN 1024

static int checked, problems, id_count;
static struct { char id[16]; char path[PATHLEN]; } ids[MAX_IDS];
/* kind: what the app can fix by itself */
enum { MANUAL, CHMOD, MOVE };
static struct item { int kind; char path[PATHLEN]; char what[200]; char fix[200]; } items[MAX_PROBLEMS];

static void join(char *out, const char *a, const char *b) {
    snprintf(out, PATHLEN, "%s/%s", a, b);
}

static int exists(const char *dir, const char *name) {
    char p[PATHLEN];
    struct stat st;
    join(p, dir, name);
    return stat(p, &st) == 0;
}

static int is_dir(const char *p) {
    struct stat st;
    return stat(p, &st) == 0 && S_ISDIR(st.st_mode);
}

static int looks_like_game(const char *dir) {
    return exists(dir, "eboot.bin") || exists(dir, "sce_sys");
}

static void problem(int kind, const char *path, const char *what, const char *fix) {
    if (problems < MAX_PROBLEMS) {
        struct item *it = &items[problems];
        it->kind = kind;
        snprintf(it->path, sizeof it->path, "%s", path);
        snprintf(it->what, sizeof it->what, "%s", what);
        snprintf(it->fix, sizeof it->fix, "%s", fix);
    }
    problems++;
}

/* Copies the "titleId" value from sce_sys/param.json; returns 0 if not found. */
static int read_title_id(const char *dir, char *id, size_t size) {
    static char buf[65536];
    char p[PATHLEN];
    join(p, dir, "sce_sys/param.json");
    FILE *f = fopen(p, "rb");
    if (!f) return 0;
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[n] = 0;
    char *s = strstr(buf, "\"titleId\"");
    if (!s || !(s = strchr(s + 9, ':')) || !(s = strchr(s, '"'))) return 0;
    s++;
    size_t len = strcspn(s, "\"");
    if (len == 0 || len >= size) return 0;
    memcpy(id, s, len);
    id[len] = 0;
    return 1;
}

static void check_game(const char *dir) {
    char p[PATHLEN], id[16];
    struct stat st;
    checked++;

    join(p, dir, "eboot.bin");
    if (stat(p, &st) != 0)
        problem(MANUAL, dir, "eboot.bin is missing.", "Copy the whole folder again.");
    else if (!(st.st_mode & 0111))
        problem(CHMOD, dir, "eboot.bin is not marked as executable.",
                "Set permissions to 755 by FTP. ShadowMount+ may already do this "
                "on internal or extended storage.");

    if (!exists(dir, "sce_sys/param.json")) {
        if (!exists(dir, "sce_sys/param.sfo"))
            problem(MANUAL, dir, "sce_sys/param.json (or param.sfo) is missing.",
                    "Copy the sce_sys folder again.");
        return;
    }
    if (!read_title_id(dir, id, sizeof id)) {
        problem(MANUAL, dir, "Could not read titleId from param.json.",
                "The file may be damaged or incomplete. Copy it again.");
        return;
    }
    for (int i = 0; i < id_count; i++) {
        if (strcmp(ids[i].id, id) == 0) {
            char what[PATHLEN + 64];
            snprintf(what, sizeof what, "Same title ID %s as %s", id, ids[i].path);
            problem(MANUAL, dir, what, "Keep only one of the two folders.");
            return;
        }
    }
    if (id_count < MAX_IDS) {
        snprintf(ids[id_count].id, sizeof ids[0].id, "%s", id);
        snprintf(ids[id_count].path, PATHLEN, "%s", dir);
        id_count++;
    }
}

/* A folder without game files: is the game one level further down? */
static void check_nested(const char *dir) {
    DIR *d = opendir(dir);
    if (!d) return;
    struct dirent *e;
    char p[PATHLEN];
    while ((e = readdir(d))) {
        if (e->d_name[0] == '.') continue;
        join(p, dir, e->d_name);
        if (is_dir(p) && looks_like_game(p))
            problem(MOVE, p, "This is one folder too deep for the default scan depth.",
                    "Move it up one level (or set scan depth to 2 in ShadowMount+).");
    }
    closedir(d);
}

static void scan(const char *root) {
    DIR *d = opendir(root);
    if (!d) return;
    struct dirent *e;
    char p[PATHLEN];
    while ((e = readdir(d))) {
        if (e->d_name[0] == '.') continue;
        /* these have their own entries in the scan list */
        if (!strcmp(e->d_name, "homebrew") || !strcmp(e->d_name, "etaHEN") ||
            !strcmp(e->d_name, "backports")) continue;
        join(p, root, e->d_name);
        if (!is_dir(p)) continue;
        if (looks_like_game(p)) check_game(p);
        else check_nested(p);
    }
    closedir(d);
}

static void scan_all(int argc, char **argv) {
    checked = problems = id_count = 0;
    if (argc > 1) {
        for (int i = 1; i < argc; i++) scan(argv[i]);
        return;
    }
    char p[64];
    scan("/data/homebrew");
    scan("/data/etaHEN/games");
    for (int i = 0; i < 2; i++) {
        snprintf(p, sizeof p, "/mnt/ext%d/homebrew", i); scan(p);
        snprintf(p, sizeof p, "/mnt/ext%d/etaHEN/games", i); scan(p);
        snprintf(p, sizeof p, "/mnt/ext%d", i); scan(p);
    }
    for (int i = 0; i < 8; i++) {
        snprintf(p, sizeof p, "/mnt/usb%d/homebrew", i); scan(p);
        snprintf(p, sizeof p, "/mnt/usb%d/etaHEN/games", i); scan(p);
        snprintf(p, sizeof p, "/mnt/usb%d", i); scan(p);
    }
}

/* Fixes one problem. Only two safe repairs: nothing is deleted or overwritten. */
static int repair(const struct item *it) {
    char p[PATHLEN];
    struct stat st;
    if (it->kind == CHMOD) {
        join(p, it->path, "eboot.bin");
        return chmod(p, 0755) == 0 && stat(p, &st) == 0 && (st.st_mode & 0111);
    }
    if (it->kind != MOVE) return 0;
    /* root/outer/game -> root/game */
    snprintf(p, sizeof p, "%s", it->path);
    char *name = strrchr(p, '/');
    if (!name) return 0;
    *name = 0;
    char *outer = strrchr(p, '/');
    if (!outer) return 0;
    char dest[PATHLEN];
    snprintf(dest, sizeof dest, "%.*s%s", (int)(outer - p), p, it->path + (name - p));
    if (lstat(dest, &st) == 0) return 0; /* something is already there */
    return rename(it->path, dest) == 0;
}

/* GET /p<N> answers one page: "checked problems fixed", then
 * kind<TAB>path<TAB>what<TAB>fix. GET /r<N> scans again first.
 * GET /f<I> fixes problem I, GET /a0 fixes all it can; both scan again. */
static void answer(int c, int argc, char **argv) {
    char req[512];
    ssize_t n = recv(c, req, sizeof req - 1, 0);
    if (n < 7) return;
    req[n] = 0;
    if (strncmp(req, "GET /", 5) || !req[5] || !strchr("prfa", req[5])) return;
    int arg = atoi(req + 6), fixed = 0, page = 0;
    int listed = problems < MAX_PROBLEMS ? problems : MAX_PROBLEMS;
    if (req[5] == 'f' && arg >= 0 && arg < listed) fixed = repair(&items[arg]);
    if (req[5] == 'a')
        for (int i = 0; i < listed; i++) fixed += repair(&items[i]);
    if (req[5] != 'p') scan_all(argc, argv);
    if ((req[5] == 'p' || req[5] == 'r') && arg >= 0 && arg <= MAX_PROBLEMS) page = arg;

    static char body[3800];
    int len = snprintf(body, sizeof body, "smdoctor %d %d %d\n", checked, problems, fixed);
    for (int i = page * PER_PAGE; i < (page + 1) * PER_PAGE && i < problems && i < MAX_PROBLEMS; i++)
        len += snprintf(body + len, sizeof body - len, "%d\t%.159s\t%s\t%s\n",
                        items[i].kind, items[i].path, items[i].what, items[i].fix);
    char head[128];
    int h = snprintf(head, sizeof head,
                     "HTTP/1.1 200 OK\r\nContent-Length: %d\r\nConnection: close\r\n\r\n", len);
    send(c, head, h, 0);
    send(c, body, len, 0);
}

int main(int argc, char **argv) {
    signal(SIGPIPE, SIG_IGN);
    int s = socket(AF_INET, SOCK_STREAM, 0), one = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_port = htons(PORT);
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    /* a busy port means a copy is already running: leave it to that one */
    if (s < 0 || bind(s, (struct sockaddr *)&a, sizeof a) || listen(s, 4)) return 0;
    scan_all(argc, argv);
    for (;;) {
        int c = accept(s, NULL, NULL);
        if (c < 0) { sleep(1); continue; }
        struct timeval t = {1, 0};
        setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t);
        answer(c, argc, argv);
        close(c);
    }
}
