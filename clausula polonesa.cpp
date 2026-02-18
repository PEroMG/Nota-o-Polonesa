// clausula polonesa.cpp : Este arquivo cont√©m a fun√ß√£o 'main'. A execu√ß√£o do programa come√ßa e termina ali.
//

#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <typeinfo>
#include <math.h>
#include <exception>
#include <algorithm>
#include <functional>


// used to guarante no repitition in chars
enum maping : char {
    cos_op = 'c',
    sin_op = 's',
    tan_op = 't',
    acos_op = 'C',
    asin_op = 'S',
    atan_op = 'T',

    cosh_op = '\n',
    sinh_op = '\b',
    tanh_op = '\t',
    acosh_op = '\f',
    asinh_op = '\v',
    atanh_op = '\a',

    leftb = '(',
    rightb = ')',

    sum_op = '+',
    sub_op = '-',
    mut_op = '*',
    div_op = '/',
    mod_op = '%',
    exp_op = '^',
    fact_op = '!',
    sfact_op = '?',

    abs_op = 'a',
    log_op = 'l',
    ln_op = 'L'
};

int prioridade(const char& op) {
    if ('(' == op) { return 0; } // parenteses tem maior prioridade, porem so queremos que o codigo na seÁ„o ')' mexa com ele, entao usamos 0
    if ('+' == op or '-' == op) { return 1; }
    if ('?' == op ) { return 1; }
    if ('*' == op or '/' == op or '%' == op) { return 3; }
    if ('!' == op) { return 4; }
    if ('^' == op) { return 5; }
    else { return 6; } // cover all transiente operations {cos, sin, tan, cosh, log and others}
}

inline bool negative_left_op(const char& op) { 
    // se o operador for ), indica que estamos com uma expreÁ„o  (treco) - numero
    return  !isdigit(op) and op != ')';
}

inline int isletter(const char& letter) {
    return ('a' <= letter && 'z' >= letter) || ('A' <= letter && 'Z' >= letter);
}

inline int char_to_digit(const char& digit) {
    return digit - '0';
}

int fatorial(const int& a) {
    return (a > 1 ? a * fatorial(a - 1) : 1);
}

int sum_fatorial(const int& a) { return a > 1 ? a + sum_fatorial(a - 1) : 0; }

long double calcular(const char& op, const long double a, const long double& b = 0) {

#define operar(c) case 'c' ## : return a c b ;
    switch (op)
    {
    case sum_op: return a + b;
    case sub_op: return a - b;
    case mut_op: return a * b;
    case div_op: return a / b;
    case mod_op: return a - b * floor(a / b);
    case sfact_op: return sum_fatorial(b);
    case fact_op: return fatorial(b);
    case exp_op: return pow(a, b);

    case cos_op: return cos(b);
    case sin_op: return sin(b);
    case tan_op: return tan(b);
    case acos_op:return acos(b);
    case asin_op:return asin(b);
    case atan_op:return atan(b);

    case log_op: return std::log10(b);
    case ln_op: return std::log(b);

    case abs_op: return std::abs(b);
    default:
        std::cout << "op not found: " << int(op);
        exit(1);
        break;
    }
}

inline bool one_side_op(const char& op) {
    return op != sum_op and op != sub_op and op != mut_op and op != div_op and op != mod_op and op != exp_op; // ser diferente de todas as operaÁıes de dois lados, indica apenas ter 1 lado
}

// 5*(3+2)/2
//*3+2 // ao achar algo de menor prioridade do que se encontra na stack. Se deve resolver tudo na stack
long double resolver(const std::string& exp) {

    char current_op;
    long double a = 0;
    long double b = 0;


    int i = 0;
    std::vector<char> ops; ops.reserve(exp.size() / 4);
    std::vector<long double> values; values.reserve(exp.size() * 2 / 3);
    bool negative = false;
    for (i = 0; i < exp.size(); i++) {

        if (exp[i] == '-' and ((0 == i) or negative_left_op(exp[i-1])) or isdigit(exp[i]) ) {

            int first_d = i;
            while (isdigit(exp[i]) or exp[i] == '-' or exp[i] == '.') { i++; }
            
            values.emplace_back(std::stod(std::string(exp.begin() + first_d, exp.begin() + i)) );
            i--; // reduz pois est· na posiÁ„o com o proxima operaÁ„o e o for vai imlementar em 1

        }else if (exp[i] == '(') {
            ops.push_back('(');
        }else if (exp[i] == ')') {

            while (ops[ops.size() - 1] != '(' and !ops.empty()) { // resolve tudo que der atÈ o parenteses, j· que o mesmo È de maior prioridade
                current_op = ops[ops.size() - 1];

                ops.pop_back();

                b = values[values.size() - 1];
                values.pop_back();
                if (!one_side_op(current_op)) { a = values[values.size() - 1]; values.pop_back(); }


                values.emplace_back(calcular(current_op, a, b));
            }
            ops.pop_back(); // remove o '(', pois sai do loop se ultimo elemento for '( ou se estiver vazio
        }
        else { // deve ser uma operaÁ„o matematica, logo devemos inserir na pilha, caso na pilha tenha algo de mais precedencia.
            //Devemos resolver os conteudos da pilha
            char new_op = exp[i];
            if (isletter(new_op)) {
                int world0 = i;
                while(isletter(exp[i])) {
                    i++;
                }
                std::string world(exp.begin() + world0, exp.begin() + i);
                i--;

                if ("e" == world) { values.push_back(2.71828182845904523536); continue; }
                if ("pi" == world) { values.push_back(3.14159265358979323846); continue; }

                if ("cos" == world) { new_op = cos_op; }
                if ("sin" == world) { new_op = sin_op; }
                if ("tan" == world) { new_op = tan_op; }
                if ("acos" == world) { new_op = acos_op; }
                if ("asin" == world) { new_op = asin_op; }
                if ("atan" == world) { new_op = atan_op; }

                if ("cosh" == world) { new_op = cosh_op; }
                if ("sinh" == world) { new_op = sinh_op; }
                if ("tanh" == world) { new_op = tan_op; }
                if ("acosh" == world) { new_op = acosh_op; }
                if ("asinh" == world) { new_op = asinh_op; }
                if ("atanh" == world) { new_op = atanh_op; }

                if ("log" == world) { new_op = log_op; }
                if ("ln" == world) { new_op = ln_op; }

                if ("abs" == world) { new_op = 'a'; }
                
            }

            while (!ops.empty() and prioridade(ops[ops.size() - 1]) > prioridade(new_op)) {//resolve
                current_op = ops[ops.size() - 1];
                
                ops.pop_back();

                b = values[values.size() - 1];
                values.pop_back();
                if (!one_side_op(current_op)) { a = values[values.size() - 1]; values.pop_back();}
        

                values.emplace_back(calcular(current_op, a, b));
            }
         
            ops.emplace_back(new_op);
            

        }
    }
    

    while (!ops.empty() and !values.empty()) {
        current_op = ops.back();
        ops.pop_back();

        b = values.back();
        values.pop_back();
        if(!one_side_op(current_op)){
            a = values[values.size() - 1];  
            values.pop_back();
        }
       

        values.emplace_back(calcular(current_op, a, b));
    }

    return values[0];
}






int main()
{
    
    std::string line = "cos(pi)*3";

    std::cout << resolver(line);
    
}

// Executar programa: Ctrl + F5 ou Menu Depurar > Iniciar Sem Depura√ß√£o
// Depurar programa: F5 ou menu Depurar > Iniciar Depura√ß√£o

// Dicas para Come√ßar: 
//   1. Use a janela do Gerenciador de Solu√ß√µes para adicionar/gerenciar arquivos
//   2. Use a janela do Team Explorer para conectar-se ao controle do c√≥digo-fonte
//   3. Use a janela de Sa√≠da para ver mensagens de sa√≠da do build e outras mensagens
//   4. Use a janela Lista de Erros para exibir erros
//   5. Ir Para o Projeto > Adicionar Novo Item para criar novos arquivos de c√≥digo, ou Projeto > Adicionar Item Existente para adicionar arquivos de c√≥digo existentes ao projeto
//   6. No futuro, para abrir este projeto novamente, v√° para Arquivo > Abrir > Projeto e selecione o arquivo. sln
