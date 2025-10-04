#include"compiler.h"
#include<stdlib.h>
#include"helpers/vector.h"
struct lex_process*lex_process_create(struct compile_process*compiler,struct lex_process_functions*functions,void*private)
{
    // 使用 calloc 在堆（heap）上分配一块内存，用于存储 struct lex_process 类型的对象。
    // calloc 会将分配的内存初始化为零（所有字节设为 0）。
    struct lex_process*process=calloc(1,sizeof(struct lex_process));
    process->function=functions;
    process->token_vec=vector_create(sizeof(struct token));
    process->compiler=compiler;
    process->private=private;
    //设置行和线
    process->pos.line=1;
    process->pos.col=0;
    return process;
}
void lex_process_free(struct lex_process*process)
{
    vector_free(process->token_vec);
    // free() 会释放之前通过 malloc、calloc 或 realloc 分配的堆内存
    free(process);
}
void*lex_process_private(struct lex_process*process)
{
    return process->private;
}
struct vector*lex_process_tokens(struct lex_process*process)
{
    return process->token_vec;
}
