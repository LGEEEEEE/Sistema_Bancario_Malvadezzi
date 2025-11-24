/*
 * ARQUIVO: main.c
 * sistema bancario basico em c
 * trabalho pratico de algoritmos e programacao
 * COMPILACAO: gcc -o banco main.c -Wall
 * EXECUCAO: ./banco
 */

#include <stdio.h>  // importa funcoes de entrada e saida (printf, scanf, fgets)
#include <string.h> // importa funcoes para manipular textos (strcpy, strlen, strcmp)
#include <ctype.h>  // importa funcoes para testar caracteres (isdigit)
#include <locale.h> // importa funcao para aceitar acentos no windows
#include <windows.h> // importa funcoes do windows (SetConsoleOutputCP)

// --- definicao de constantes (para nao usar numeros magicos no codigo) ---
#define MAX_CONTAS 100      // define o tamanho maximo do vetor de contas
#define TAM_NOME 100        // define o tamanho maximo do nome do cliente
#define TAM_CPF 15          // define o tamanho do cpf
#define TAM_AGENCIA 10      // define o tamanho do texto da agencia
#define TAM_TELEFONE 20     // define o tamanho do texto do telefone
#define ATIVA 1             // define que o numero 1 representa conta ativa
#define ENCERRADA 0         // define que o numero 0 representa conta encerrada

// --- definicao da estrutura (molde) da conta ---
typedef struct {
    int numero;                 // variavel inteira para o numero da conta
    char nome[TAM_NOME];        // vetor de char (string) para o nome
    char cpf[TAM_CPF];          // vetor de char para o cpf
    char agencia[TAM_AGENCIA];  // vetor de char para a agencia
    char telefone[TAM_TELEFONE];// vetor de char para o telefone
    double saldo;               // variavel decimal para o dinheiro
    int status;                 // variavel inteira para o estado (1 ou 0)
} Conta;

// --- prototipos (avisos para o compilador que estas funcoes existem la embaixo) ---
int encontrar_conta_por_numero(const Conta contas[], int qtd, int numero);
int encontrar_conta_por_cpf(const Conta contas[], int qtd, const char* cpf);
int abrir_conta(Conta contas[], int* qtd, int proximo_numero, const char* nome, 
                const char* cpf, const char* agencia, const char* telefone);
int depositar(Conta contas[], int qtd, int numero, double valor);
int sacar(Conta contas[], int qtd, int numero, double valor);
int transferir(Conta contas[], int qtd, int origem, int destino, double valor);
int atualizar_contato(Conta contas[], int qtd, int numero, 
                      const char* novo_telefone, const char* nova_agencia);
int encerrar_conta(Conta contas[], int qtd, int numero);
void listar_contas(const Conta contas[], int qtd, int filtro_status);
void mostrar_dados(const Conta* c);
void limpar_buffer();
int validar_cpf(const char* cpf);

// --- implementacao das funcoes auxiliares ---

// funcao para limpar o lixo (enter) do buffer do teclado
void limpar_buffer() {
    int c; // cria variavel temporaria para ler caracteres
    // loop: le caractere por caractere ate achar o 'enter' (\n) ou fim de arquivo
    while ((c = getchar()) != '\n' && c != EOF);
}

// funcao simples para verificar se cpf tem 11 numeros
int validar_cpf(const char* cpf) {
    int i, digitos = 0; // variaveis para o loop e contagem
    // loop que percorre cada letra do cpf ate o fim da string (\0)
    for (i = 0; cpf[i] != '\0'; i++) {
        // se o caractere atual for um numero (0-9)
        if (isdigit(cpf[i])) digitos++; // aumenta a contagem
    }
    // retorna 1 (verdadeiro) se tiver 11 digitos, senao 0 (falso)
    return digitos == 11;
}

// --- funcoes de busca ---

// busca a posicao da conta no vetor usando o numero dela
int encontrar_conta_por_numero(const Conta contas[], int qtd, int numero) {
    // loop que vai do zero ate a quantidade de contas existentes
    for (int i = 0; i < qtd; i++) {
        // verifica se o numero da conta na posicao 'i' eh igual ao procurado
        if (contas[i].numero == numero) {
            return i; // se achou, retorna o indice (posicao no vetor)
        }
    }
    return -1; // se rodou tudo e nao achou, retorna -1
}

// busca a posicao da conta no vetor usando o cpf
int encontrar_conta_por_cpf(const Conta contas[], int qtd, const char* cpf) {
    // loop por todas as contas cadastradas
    for (int i = 0; i < qtd; i++) {
        // compara a string cpf da conta com o cpf buscado (0 significa iguais)
        if (strcmp(contas[i].cpf, cpf) == 0) {
            return i; // retorna a posicao encontrada
        }
    }
    return -1; // retorna -1 se nao achou ninguem
}

// --- funcoes principais do sistema ---

// funcao para criar uma nova conta
int abrir_conta(Conta contas[], int* qtd, int proximo_numero, const char* nome,
                const char* cpf, const char* agencia, const char* telefone) {
    
    // verifica se ja atingiu o maximo de contas (usando ponteiro *qtd)
    if (*qtd >= MAX_CONTAS) {
        printf("Não foi possível cadastrar sua conta. O limite de contas foi atingido.\n"); // avisa erro
        return 0; // retorna 0 para indicar falha
    }
    
    // chama a validacao de digitos do cpf
    if (!validar_cpf(cpf)) {
        printf("CPF inválido. Deve conter 11 digitos. Confira seus dados e os insira corretamente\n"); // avisa erro
        return 0; //retorna falha
    }
    
    // verifica se esse cpf ja existe no sistema
    int idx = encontrar_conta_por_cpf(contas, *qtd, cpf);
    // se achou alguem (idx != -1) e essa conta esta ativa
    if (idx != -1 && contas[idx].status == ATIVA) {
        printf("Já existe uma conta ativa com este CPF.\n"); // avisa erro
        return 0; // retorna falha
    }
    
    // prepara uma nova variavel do tipo conta
    Conta nova;
    nova.numero = proximo_numero; // define o numero automaticente
    
    // copia o nome recebido para a estrutura, limitando o tamanho para nao estourar
    strncpy(nova.nome, nome, TAM_NOME - 1);
    nova.nome[TAM_NOME - 1] = '\0'; // garante que a string termine com \0
    
    strncpy(nova.cpf, cpf, TAM_CPF - 1); // copia cpf
    nova.cpf[TAM_CPF - 1] = '\0'; // fecha string cpf
    
    strncpy(nova.agencia, agencia, TAM_AGENCIA - 1); // copia agencia
    nova.agencia[TAM_AGENCIA - 1] = '\0'; // fecha string agencia
    
    strncpy(nova.telefone, telefone, TAM_TELEFONE - 1); // copia telefone
    nova.telefone[TAM_TELEFONE - 1] = '\0'; // fecha string telefone
    
    nova.saldo = 0.0; // conta comeca zerada
    nova.status = ATIVA; // conta nasce ativa
    
    contas[*qtd] = nova; // coloca a conta criada dentro do vetor na posicao atual
    (*qtd)++; // incrementa o contador total de contas (via ponteiro)
    
    printf("Conta cadastrada e aberta com sucesso! Numero da conta: %d\n", proximo_numero); // sucesso
    return 1; // retorna 1 indicando sucesso
}

// funcao para depositar dinheiro
int depositar(Conta contas[], int qtd, int numero, double valor) {
    // verifica se o valor eh positivo
    if (valor <= 0) {
        printf("Não foi possível realiazar a operação. O valor de deposito deve ser maior que zero.\n"); // erro
        return 0;
    }
    
    // procura a conta pelo numero
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) { // se nao achou
        printf("Conta não encontrada. Confira os dados e os insira corretamente\n"); // erro
        return 0;
    }
    
    // verifica se a conta esta encerrada
    if (contas[idx].status == ENCERRADA) {
        printf("Depósito não autorizado: pois a conta está encerrada.\n"); // erro
        return 0;
    }
    
    contas[idx].saldo += valor; // soma o valor ao saldo atual
    printf("Depósito realizado com sucesso! Novo saldo: R$ %.2f\n", contas[idx].saldo); // sucesso
    return 1;
}

// funcao para sacar dinheiro
int sacar(Conta contas[], int qtd, int numero, double valor) {
    // valida valor positivo
    if (valor <= 0) {
        printf("Saque não autorizado: Valor de saque deve ser maior que zero.\n");
        return 0;
    }
    
    // busca a conta
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) {
        printf("Saque não autorizado: a conta nao foi localizada.\n");
        return 0;
    }
    
    // valida status
    if (contas[idx].status == ENCERRADA) {
        printf("Saque não autorizado: não é possivel sacar de conta encerrada.\n");
        return 0;
    }
    
    // verifica se tem dinheiro suficiente
    if (contas[idx].saldo < valor) {
        printf("Saque não autorizado: saldo insuficiente. Saldo atual: R$ %.2f\n", contas[idx].saldo);
        return 0;
    }
    
    contas[idx].saldo -= valor; // subtrai o valor do saldo
    printf("Saque realizado com sucesso! Novo saldo: R$ %.2f\n", contas[idx].saldo);
    return 1;
}

// funcao de transferencia entre duas contas
int transferir(Conta contas[], int qtd, int origem, int destino, double valor) {
    // valida valor positivo
    if (valor <= 0) {
        printf("Transferencia não autorizada: valor de transferencia deve ser maior que zero.\n");
        return 0;
    }
    
    // busca conta de origem
    int idx_origem = encontrar_conta_por_numero(contas, qtd, origem);
    if (idx_origem == -1) {
        printf("Transferencia não autorizada: conta de origem nao encontrada.\n");
        return 0;
    }
    
    // busca conta de destino
    int idx_destino = encontrar_conta_por_numero(contas, qtd, destino);
    if (idx_destino == -1) {
        printf("Transferencia não autorizada: Conta de destino nao encontrada.\n");
        return 0;
    }
    
    // verifica se origem ta encerrada
    if (contas[idx_origem].status == ENCERRADA) {
        printf("Transferencia não autorizada: Conta de origem esta encerrada.\n");
        return 0;
    }
    
    // verifica se destino ta encerrada
    if (contas[idx_destino].status == ENCERRADA) {
        printf("Transferencia não autorizada: Conta de destino esta encerrada.\n");
        return 0;
    }
    
    // verifica saldo da origem
    if (contas[idx_origem].saldo < valor) {
        printf("Transferencia não autorizada: Saldo insuficiente na conta de origem. Saldo: R$ %.2f\n", 
               contas[idx_origem].saldo);
        return 0;
    }
    
    contas[idx_origem].saldo -= valor; // tira de quem envia
    contas[idx_destino].saldo += valor; // poe em quem recebe
    printf("Transferencia realizada com sucesso!\n");
    printf("Novo saldo conta %d: R$ %.2f\n", origem, contas[idx_origem].saldo);
    printf("Novo saldo conta %d: R$ %.2f\n", destino, contas[idx_destino].saldo);
    return 1;
}

// atualiza dados cadastrais
int atualizar_contato(Conta contas[], int qtd, int numero,
                      const char* novo_telefone, const char* nova_agencia) {
    // busca conta
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) {
        printf("Conta não encontrada.\n");
        return 0;
    }
    
    // se o novo telefone nao for nulo nem vazio
    if (novo_telefone != NULL && strlen(novo_telefone) > 0) {
        // copia o novo telefone para a struct
        strncpy(contas[idx].telefone, novo_telefone, TAM_TELEFONE - 1);
        contas[idx].telefone[TAM_TELEFONE - 1] = '\0'; // garante finalizacao da string
    }
    
    // se a nova agencia nao for nula nem vazia
    if (nova_agencia != NULL && strlen(nova_agencia) > 0) {
        // copia a nova agencia
        strncpy(contas[idx].agencia, nova_agencia, TAM_AGENCIA - 1);
        contas[idx].agencia[TAM_AGENCIA - 1] = '\0';
    }
    
    printf("Dados atualizados com sucesso!\n");
    return 1;
}

// encerra (desativa) uma conta
int encerrar_conta(Conta contas[], int qtd, int numero) {
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) {
        printf(" A Conta não foi encontrada.\n");
        return 0;
    }
    
    // se ja estiver encerrada, avisa
    if (contas[idx].status == ENCERRADA) {
        printf("Conta já está encerrada.\n");
        return 0;
    }
    
    // regra de negocio: saldo deve ser zero
    if (contas[idx].saldo != 0.0) {
        printf("Sua conta só pode ser encerrada com saldo zero. Seu saldo atual é de: R$ %.2f\n",
               contas[idx].saldo);
        return 0;
    }
    
    contas[idx].status = ENCERRADA; // altera o status para 0
    printf("Conta encerrada com sucesso!\n");
    return 1;
}

// lista todas ou algumas contas
void listar_contas(const Conta contas[], int qtd, int filtro_status) {
    printf("\n========== LISTA DE CONTAS ==========\n");
    int encontradas = 0; // contador para saber se achou alguma
    
    // percorre todas as contas
    for (int i = 0; i < qtd; i++) {
        // se filtro nao for -1 (todos) E o status da conta for diferente do filtro
        if (filtro_status != -1 && contas[i].status != filtro_status) {
            continue; // pula para a proxima iteracao do loop
        }
        
        encontradas++; // achou uma conta valida
        printf("\nConta #%d\n", contas[i].numero);
        printf("  Nome: %s\n", contas[i].nome);
        printf("  CPF: %s\n", contas[i].cpf);
        printf("  Agência: %s\n", contas[i].agencia);
        printf("  Telefone: %s\n", contas[i].telefone);
        printf("  Saldo: R$ %.2f\n", contas[i].saldo);
        // operador ternario: se ativa imprime ATIVA, senao ENCERRADA
        printf("  Status: %s\n", contas[i].status == ATIVA ? "ATIVA" : "ENCERRADA");
        printf("-------------------------------------\n");
    }
    
    if (encontradas == 0) {
        printf("Nenhuma conta encontrada com os critérios especificados.\n");
    } else {
        printf("Total de contas listadas: %d\n", encontradas);
    }
}

// mostra os dados de uma unica conta
void mostrar_dados(const Conta* c) {
    printf("\n========== DADOS DA CONTA ==========\n");
    printf("Número: %d\n", c->numero); // acessa via ponteiro (setinha ->)
    printf("Nome: %s\n", c->nome);
    printf("CPF: %s\n", c->cpf);
    printf("Agência: %s\n", c->agencia);
    printf("Telefone: %s\n", c->telefone);
    printf("Saldo: R$ %.2f\n", c->saldo);
    printf("Status: %s\n", c->status == ATIVA ? "ATIVA" : "ENCERRADA");
    printf("====================================\n");
}

// --- funcao principal (main) ---
int main() {
    SetConsoleOutputCP(65001); // configura o idioma para portugues (acentos)
    setbuf(stdout, NULL); // desativa buffer de saida para texto aparecer na hora no vs code

    Conta contas[MAX_CONTAS]; // declara o vetor principal de contas na memoria
    int qtd_contas = 0; // inicia contador de contas com zero
    int proximo_numero = 1001; // define o primeiro numero de conta a ser gerado
    int opcao; // variavel para guardar a escolha do menu
    
    printf("========================================\n");
    printf("   SISTEMA BANCARIO MALVADEZZI - GESTAO DE CONTAS\n");
    printf("========================================\n");
    
    // loop do-while: executa pelo menos uma vez e repete ate sair
    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1. Abrir conta\n");
        printf("2. Depositar\n");
        printf("3. Sacar\n");
        printf("4. Transferir\n");
        printf("5. Consultar saldo e dados\n");
        printf("6. Atualizar telefone e agência\n");
        printf("7. Listar contas\n");
        printf("8. Encerrar conta\n");
        printf("9. Sair\n");
        printf("====================================\n");
        printf("Escolha uma opcao: ");
        
        // tenta ler um numero inteiro. se falhar (usuario digitar letra)...
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer(); // limpa o buffer do teclado
            printf("Opcao invalida.\n"); // avisa erro
            continue; // volta para o inicio do loop do-while
        }
        limpar_buffer(); // consome o 'enter' que sobrou do scanf
        
        // switch verifica o valor da variavel opcao
        switch (opcao) {
            case 1: { // bloco da opcao 1: abrir conta
                // declara variaveis temporarias para ler dados
                char nome[TAM_NOME], cpf[TAM_CPF], agencia[TAM_AGENCIA], telefone[TAM_TELEFONE];
                
                printf("\n--- Abrir Nova Conta ---\n");
                printf("Nome completo: ");
                fgets(nome, TAM_NOME, stdin); // le string com espacos
                nome[strcspn(nome, "\n")] = '\0'; // remove o enter (\n) do final da string lida
                
                printf("CPF (somente numeros): ");
                fgets(cpf, TAM_CPF, stdin);
                cpf[strcspn(cpf, "\n")] = '\0'; // remove enter
                
                printf("Agencia: ");
                fgets(agencia, TAM_AGENCIA, stdin);
                agencia[strcspn(agencia, "\n")] = '\0'; // remove enter
                
                printf("Telefone: ");
                fgets(telefone, TAM_TELEFONE, stdin);
                telefone[strcspn(telefone, "\n")] = '\0'; // remove enter
                
                // chama a funcao abrir_conta passando o endereco (&) de qtd_contas
                if (abrir_conta(contas, &qtd_contas, proximo_numero, nome, cpf, agencia, telefone)) {
                    proximo_numero++; // se deu certo, incrementa o proximo numero disponivel
                }
                break; // sai do switch
            }
            
            case 2: { // bloco da opcao 2: depositar
                int numero;
                double valor;
                printf("\n--- Depositar ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero); // le numero da conta
                printf("Valor do deposito: R$ ");
                scanf("%lf", &valor); // le valor double
                limpar_buffer(); // limpa enter
                // chama funcao depositar passando as variaveis
                depositar(contas, qtd_contas, numero, valor);
                break;
            }
            
            case 3: { // bloco da opcao 3: sacar
                int numero;
                double valor;
                printf("\n--- Sacar ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero);
                printf("Valor do saque: R$ ");
                scanf("%lf", &valor);
                limpar_buffer();
                sacar(contas, qtd_contas, numero, valor);
                break;
            }
            
            case 4: { // bloco da opcao 4: transferir
                int origem, destino;
                double valor;
                printf("\n--- Transferir ---\n");
                printf("Numero da conta de origem: ");
                scanf("%d", &origem);
                printf("Numero da conta de destino: ");
                scanf("%d", &destino);
                printf("Valor da transferencia: R$ ");
                scanf("%lf", &valor);
                limpar_buffer();
                // chama funcao transferir com os tres dados
                transferir(contas, qtd_contas, origem, destino, valor);
                break;
            }
            
            case 5: { // bloco da opcao 5: consultar
                int tipo_busca, numero;
                char cpf[TAM_CPF];
                printf("\n--- Consultar Conta ---\n");
                printf("1. Buscar por numero da conta\n");
                printf("2. Buscar por CPF\n");
                printf("Escolha: ");
                scanf("%d", &tipo_busca);
                limpar_buffer();
                
                int idx = -1; // inicializa indice como "nao encontrado"
                
                if (tipo_busca == 1) { // busca por numero
                    printf("Numero da conta: ");
                    scanf("%d", &numero);
                    limpar_buffer();
                    idx = encontrar_conta_por_numero(contas, qtd_contas, numero);
                } else if (tipo_busca == 2) { // busca por cpf
                    printf("CPF: ");
                    fgets(cpf, TAM_CPF, stdin);
                    cpf[strcspn(cpf, "\n")] = '\0'; // remove enter
                    idx = encontrar_conta_por_cpf(contas, qtd_contas, cpf);
                } else {
                    printf("Opcao invalida.\n");
                    break;
                }
                
                if (idx != -1) { // se encontrou
                    mostrar_dados(&contas[idx]); // mostra os dados passando o endereco da conta
                } else {
                    printf("Conta nao encontrada.\n");
                }
                break;
            }
            
            case 6: { // bloco da opcao 6: atualizar
                int numero;
                char telefone[TAM_TELEFONE], agencia[TAM_AGENCIA];
                printf("\n--- Atualizar Dados ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero);
                limpar_buffer();
                
                printf("Novo telefone (Enter para manter atual): ");
                fgets(telefone, TAM_TELEFONE, stdin);
                telefone[strcspn(telefone, "\n")] = '\0';
                
                printf("Nova agencia (Enter para manter atual): ");
                fgets(agencia, TAM_AGENCIA, stdin);
                agencia[strcspn(agencia, "\n")] = '\0';
                
                atualizar_contato(contas, qtd_contas, numero, telefone, agencia);
                break;
            }
            
            case 7: { // bloco da opcao 7: listar
                int filtro;
                printf("\n--- Listar Contas ---\n");
                printf("1. Todas as contas\n");
                printf("2. Somente contas ativas\n");
                printf("3. Somente contas encerradas\n");
                printf("Escolha: ");
                scanf("%d", &filtro);
                limpar_buffer();
                
                int filtro_status = -1; // padrao: mostra tudo
                if (filtro == 2) filtro_status = ATIVA; // mostra so ativas
                else if (filtro == 3) filtro_status = ENCERRADA; // mostra so encerradas
                
                listar_contas(contas, qtd_contas, filtro_status);
                break;
            }
            
            case 8: { // bloco da opcao 8: encerrar
                int numero;
                printf("\n--- Encerrar Conta ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero);
                limpar_buffer();
                encerrar_conta(contas, qtd_contas, numero);
                break;
            }
            
            case 9: { // bloco da opcao 9: sair
                char confirmacao;
                printf("\nDeseja realmente sair? (S/N): ");
                scanf("%c", &confirmacao); // le um caractere
                limpar_buffer();
                // verifica se digitou s ou S
                if (confirmacao == 'S' || confirmacao == 's') {
                    printf("\nObrigado por usar o Sistema Bancario Malvadezzi!\n");
                } else {
                    opcao = 0; // muda a opcao para nao sair do loop
                }
                break;
            }
            
            default: // caso digite qualquer outro numero
                printf("Opção inválida. Tente novamente.\n");
        }
        
    } while (opcao != 9); // repete o loop enquanto opcao for diferente de 9
    
    return 0; // finaliza o programa com sucesso
}