#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

char* fmtname(char *path)
{
  char *p;

  // Find first character after last slash.
  for(p=path+strlen(path); p >= path && *p != '/'; p--);
  p++;
  return p;
}
void tree_recursion(char *path, int depth)
{
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, O_RDONLY)) < 0)
    {
        for(int i = 0; i < depth; i++) 
                printf("  ");
        fprintf(2, "tree: cannot open %s\n", path);
        return;
    }

    if(fstat(fd, &st) < 0)
    {
        for(int i = 0; i < depth; i++) 
                printf("  ");
        fprintf(2, "tree: cannot stat %s\n", path);
        close(fd);
        return;
    }

    if (st.type == T_FILE || st.type == T_DEVICE)
    {
        for(int i = 0; i < depth; i++) 
                printf("  ");
        printf("%s\n", fmtname(path));
        close(fd);
        return;
    }
    else
    {
        for(int i = 0; i < depth; i++) 
            printf("  ");
        printf("%s/\n", fmtname(path));
    }

    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf)
    {
        for(int i = 0; i < depth; i++) 
                printf("  ");
        printf("tree: path too long\n");
        close(fd);
        return;
    }
    strcpy(buf, path);
    p = buf+strlen(buf);
    *p++ = '/';
    while(read(fd, &de, sizeof(de)) == sizeof(de))
    {
        if(de.inum == 0)
            continue;
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;
        if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
                continue;
        tree_recursion(buf, depth+1);
    }
    close(fd);
}
void tree(char *path)
{
    tree_recursion(path, 0);
}
int main(int argc, char *argv[])
{
  int i;

  if(argc < 2){
    tree(".");
    exit(0);
  }
  for(i=1; i<argc; i++)
    tree(argv[i]);
  exit(0);
}

