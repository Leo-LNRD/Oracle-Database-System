// Nome: Leonardo Dallagnol
// nUSP: 11795850
// Projeto Final de Bases de Dados - 2022

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dpi.h>

#define USER           "a11795850"
#define PASSWORD       "a11795850"
#define CONNECT_STRING "orclgrad1.icmc.usp.br:1521/pdb_elaine.icmc.usp.br"

static dpiContext* CTX = NULL;
static dpiErrorInfo ERR;

/*
	Função que mostra os erros, caso eles sejam lançados na aplicação.
	Vale ressaltar que esta é uma função de autoria da ORACLE, ou seja,
	ela é a função recomendada para identificação/tratamento de erros.
*/
int printError(void)
{
	if (CTX) dpiContext_getError(CTX, &ERR);

	fprintf(stderr, " [FAILED]\n");
	fprintf(stderr, "    FN: %s\n", ERR.fnName);
	fprintf(stderr, "    ACTION: %s\n", ERR.action);
	fprintf(stderr, "    MSG: %.*s\n", ERR.messageLength, ERR.message);

	fflush(stderr); getch();
	return DPI_FAILURE;
}

/*
	Função responsável pela impressão dos dados retornados do
	banco de dados. A impressão é formatada em uma tabela para
	melhor visualização.
*/
void fetch_data (dpiStmt* stmt)
{
	dpiData* str_1, * str_2, * str_3, * str_4, * flt_1;
	dpiNativeTypeNum nativeTypeNum;
	uint32_t bufferRowIndex;
	int found = 1;

	puts(" ________________________________ ____________________________________________________ ____________________________________________________ ____________ ___________");
	puts("|          VENDEDOR              |                        ARTISTA                     |                          OBRA                      |    SIGLA   |   PRECO   |");
	puts("|________________________________|____________________________________________________|____________________________________________________|____________|___________|");

	while (1) 
	{
		if (dpiStmt_fetch(stmt, &found, &bufferRowIndex) < 0) return printError();
		if (!found)											  break;

		if (dpiStmt_getQueryValue(stmt, 1, &nativeTypeNum, &str_1) < 0) return printError();
		if (dpiStmt_getQueryValue(stmt, 2, &nativeTypeNum, &str_2) < 0) return printError();
		if (dpiStmt_getQueryValue(stmt, 3, &nativeTypeNum, &str_3) < 0) return printError();
		if (dpiStmt_getQueryValue(stmt, 4, &nativeTypeNum, &str_4) < 0) return printError();
		if (dpiStmt_getQueryValue(stmt, 5, &nativeTypeNum, &flt_1) < 0) return printError();

		printf("| %30.*s | %50.*s | %50.*s | %10.*s | %9.2f |\n", str_1->value.asBytes.length, str_1->value.asBytes.ptr, 
														          str_2->value.asBytes.length, str_2->value.asBytes.ptr,
																  str_3->value.asBytes.length, str_3->value.asBytes.ptr, 
																  str_4->value.asBytes.length, str_4->value.asBytes.ptr, 
																  flt_1->value.asDouble);
	}

	puts("|________________________________|____________________________________________________|____________________________________________________|____________|___________|");
}

/*
	Função simples que concantena uma string que for digitada
	numa outra string que for passada por parâmetro. Vale notar
	que a concatenação é conforme os moldes dos comandos de SQL.
*/
void concatenate(char* sql, int type)
{
	char* data = (char*)calloc(100000, sizeof(char));

	if (data == NULL) return;
	else { fgets(data, 100000, stdin); data[strcspn(data, "\r\n")] = 0; }

	if (!strcmp(data, "NULO")) strcat_s(sql, 100000, "NULL, ");
	else
	{
		if (type == 1) 
		{ 
			strcat_s(sql, 100000, "'");
			strcat_s(sql, 100000, data);
			strcat_s(sql, 100000, "', ");
		}
		else
		{
			strcat_s(sql, 100000, "TO_DATE('");
			strcat_s(sql, 100000, data);
			strcat_s(sql, 100000, "', 'YYYY/MM/DD'), ");
		}
	}

	free(data);
}

/*
	Função responsável por criar o comando de insert através do uso
	da concatenação das strings que são digitadas pelo usuário. A
	concatenação é feita em uma função separada. Quando o comando
	estiver pronto, ele é executado para a inserção no banco de dados.
*/
void insert(dpiConn* conn)
{
	char * sql = (char *) calloc (100000, sizeof(char));
	dpiStmt* stmt = NULL;

	if (sql == NULL) return;
	else             system("cls");
	
	strcat_s(sql, 100000, "INSERT INTO COMPRADOR VALUES (");

	puts("Insira os dados do comprador de acordo com o que for pedido.");
	puts("Os dados que possuem asterisco sao obrigatorios.");
	puts("Caso for necessario deixar algo em branco, digitar \"NULO\".\n");

	printf("Digite o CPF* (Ex. xxx.xxx.xxx-xx) -> ");			concatenate(sql, 1);
	printf("Digite o nome -> ");								concatenate(sql, 1);
	printf("Digite a senha* -> ");								concatenate(sql, 1);
	printf("Digite o e-mail* -> ");								concatenate(sql, 1);
	printf("Digite a data de nascimento (Ex. AAAA/MM/DD) -> "); concatenate(sql, 2);
	printf("Digite a cidade em que reside -> ");				concatenate(sql, 1);
	printf("Digite a sigla do estado em que reside -> ");		concatenate(sql, 1);
	printf("Digite o CEP do local em que reside -> ");			concatenate(sql, 1);
	printf("Digite o numero da casa em que reside -> ");		concatenate(sql, 1);
	
	sql[(int)strlen(sql) - 2] = ')'; 
	sql[(int)strlen(sql) - 1] = '\0';
	
	if (dpiConn_prepareStmt(conn, 0, sql, strlen(sql), NULL, 0, &stmt) < 0) { free(sql);  return printError(); }
	if (dpiStmt_execute(stmt, DPI_MODE_EXEC_DEFAULT, NULL) < 0) { free(sql); return printError(); }
	if (dpiConn_commit(conn) < 0) { free(sql); return printError(); }

	dpiStmt_release(stmt);
	getch();
}

/*
	Função responsável por criar o comando de select com o uso do
	genero que for digitado pelo usuário. Em seguida, é chamada uma
	função que faz a impressão dos dados que foram recebidos do banco.
*/
void select(dpiConn* conn)
{
	char* genero = (char *) malloc (100000 * sizeof(char));

	if (genero == NULL) return;
	else                system("cls");

	printf("Digite o genero que sera buscado -> "); fgets(genero, 100000, stdin); genero[strcspn(genero, "\r\n")] = 0;

	if ((int)strlen(genero) > 20) { system("cls"); puts("Palavra digitada eh muito grande."); getch(); }
	else
	{
		dpiStmt* stmt = NULL;

		char* sql = (char *) malloc (350 * sizeof(char));
		char* select = "SELECT DISTINCT V.NOME, M.ARTISTA, M.OBRA, MI.SIGLA, MI.PRECO "
			           "FROM "
					   "VENDEDOR V JOIN ADICIONA A ON V.CPF = A.VENDEDOR "
					   "JOIN MUSICA M ON A.ARTISTA = M.ARTISTA AND A.OBRA = M.OBRA "
					   "JOIN MIDIA MI ON A.ARTISTA = MI.ARTISTA AND A.OBRA = MI.OBRA "
					   "WHERE "
					   "M.GENERO = '%s'";

		if (sql == NULL) { free(genero); return; }
		else sprintf_s(sql, 350, select, genero);

		if (dpiConn_prepareStmt(conn, 0, sql, strlen(sql), NULL, 0, &stmt) < 0) { free(sql); free(genero); return printError(); }
		if (dpiStmt_execute(stmt, DPI_MODE_EXEC_DEFAULT, NULL) < 0)             { free(sql); free(genero); return printError(); }

		system("cls");
		fetch_data(stmt);
		dpiStmt_release(stmt);
		free(sql); free(genero); 
		
		getch();
	}
}

/*
	Função que executa o menu da aplicação.
*/
void execute(dpiConn* conn)
{
	int op = 0;

	while (op != 3)
	{
		system("cls");

		puts("Funcionalidades:\n\n1 - Cadastro de Comprador.\n2 - Consultar Obras.\n3 - Sair.\n");
		printf("Opcao -> "); scanf_s("%d", &op); getchar();

		if      (op == 1) insert(conn);
		else if (op == 2) select(conn);
	}
}

int main()
{
	dpiConn* conn = NULL;

	if (dpiContext_create(DPI_MAJOR_VERSION, DPI_MINOR_VERSION, &CTX, &ERR) < 0)														    return printError();
	if (dpiConn_create(CTX, USER, strlen(USER), PASSWORD, strlen(PASSWORD), CONNECT_STRING, strlen(CONNECT_STRING), NULL, NULL, &conn) < 0) return printError();
	
	execute(conn);
	dpiConn_release(conn);

	return 0;
}