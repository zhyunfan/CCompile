#include<stdio.h>
#include<stdlib.h>
#include"compiler.h"
/**
 * 编译过程
 * flags:编译成.exe或其它文件
 */
struct compile_process* compile_process_create(const char*filename,const char*filename_out,int flags)
{
    FILE*file=fopen(filename,"r");
    if(!filename)
    {
        return NULL;
    }
    FILE*out_file=NULL;
    if(filename_out)
    {
        out_file=fopen(filename_out,"w");
        if(!out_file)
        {
            return NULL;
        }
    }
    //正式开始编译过程
    //声明内存，并设置内存为空
    struct compile_process*process=calloc(1,sizeof(struct compile_process));
    process->flags=flags;
    process->cfile.fp=file;
    process->ofile=out_file;
    return process;
}
char compile_process_next_char(struct lex_process*lex_process)
{
    struct compile_process*compiler=lex_process->compiler;
    compiler->pos.col+=1;
    char c=getc(compiler->cfile.fp);
    if(c=='\n')
    {
        compiler->pos.line+=1;
        compiler->pos.col=0;
    }
    return c;
}
char compile_process_peek_char(struct lex_process*lex_process)
{
    struct compile_process*compiler=lex_process->compiler;
    char c=getc(compiler->cfile.fp);
    // 将字符 c 推回到文件流 compiler->cfile.fp 中，使得下一次调用 getc 或类似函数时，会先读取这个被推回的字符。
    ungetc(c,compiler->cfile.fp);
    //只是预读，所以先读取字符（getc）再推回字符（ungetc）
    //函数返回预读到的字符 c，但文件流的状态未改变（因为字符已被推回）。
    return c;
}
void compile_process_push_char(struct lex_process*lex_process,char c)
{
    struct compile_process*compiler=lex_process->compiler;
    ungetc(c,compiler->cfile.fp);
}