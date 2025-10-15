#include"compiler.h"
#include<stdarg.h>
#include<stdlib.h>
struct lex_process_functions compiler_lex_functions={
    .next_char=compile_process_next_char,
    .peek_char=compile_process_peek_char,
    .push_char=compile_process_push_char
};
void compiler_error(struct compile_process*compiler,const char*msg,...)
{
    va_list args;//存储可变参数列表
    va_start(args,msg);//初始化 args，使其指向 msg 之后的可变参数
    vfprintf(stderr,msg,args);//将 msg 和可变参数 args 格式化后输出到 标准错误流（stderr）
    va_end(args);//释放 va_list 占用的资源（必须调用，避免内存泄漏）
    fprintf(stderr," on line %i, col %i in file %s\n",compiler->pos.line,compiler->pos.col,compiler->pos.filename);
    exit(-1);
}
void compiler_warning(struct compile_process*compiler,const char*msg,...)
{
    va_list args;
    va_start(args,msg);
    vfprintf(stderr,msg,args);
    va_end(args);
    fprintf(stderr," on line %i, col %i in file %s\n",compiler->pos.line,compiler->pos.col,compiler->pos.filename);
}
int compile_file(const char*filename,const char*out_filename,int flags)
{
    struct compile_process*process=compile_process_create(filename,out_filename,flags);
    if(!process)
        return COMPILER_FAILED_WITH_ERRORS;
    //Preform lexical analysis
    struct lex_process*lex_process=lex_process_create(process,&compiler_lex_functions,NULL);
    if(!lex_process)return COMPILER_FAILED_WITH_ERRORS;
    if(lex(lex_process)!=LEXICAL_ANALYSIS_ALL_OK)return COMPILER_FAILED_WITH_ERRORS;
    //Preform parsing

    //Preform code generation...
    return COMPILER_FILE_COMPILED_OK;
}