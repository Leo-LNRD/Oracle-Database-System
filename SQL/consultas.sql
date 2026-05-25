/* CONSULTA 1 - Listar todos os compradores, e, caso realizaram alguma compra, mostrar a quantidade de mídias compradas e o maior valor gasto em alguma compra. */

SELECT
    C.CPF,
    C.NOME,
    COUNT(V.MIDIA) AS QNT_MIDIAS,
    MAX(V.VALOR) AS MAIOR_COMPRA
FROM
    COMPRADOR C LEFT JOIN VENDA V ON C.CPF = V.COMPRADOR
GROUP BY
    C.CPF, C.NOME
ORDER BY
    CASE
        WHEN MAIOR_COMPRA IS NULL THEN 1
        ELSE 0
    END;



/* CONSULTA 2 - Listar as transportadoras do método expresso, e se houver, a entrega mais próxima.*/

SELECT 
	NOME,
	CODIGO,
	FRETE,
	DATAENTR
FROM
(
	SELECT
		T.NOME,
		E.CODIGO,
		E.FRETE,
		E.DATAENTR,
        ROW_NUMBER() OVER (PARTITION BY T.CNPJ ORDER BY E.DATAENTR ASC) AS RN
	FROM
		TRANSPORTADORA T LEFT JOIN ENTREGA E ON T.CNPJ = E.TRANSPORTADORA
	WHERE
		T.METODO = 'EXPRESSO'
)
WHERE
	RN = 1;



/* CONSULTA 3 - Listar, de forma descrescente, todos os vendedores de acordo com a média de avaliação.*/

MERGE INTO
    VENDEDOR V
USING
(
    SELECT 
        V.CPF AS DOCUMENTO, 
        AVG(A.NOTA) AS MEDIA
    FROM 
        VENDEDOR V LEFT JOIN AVALIACOES A ON V.CPF = A.CPF_VENDEDOR 
    GROUP BY 
        V.CPF
)
ON
(
    V.CPF = DOCUMENTO
)
WHEN MATCHED THEN
    UPDATE SET
        V.REPUTACAO = MEDIA
    WHERE 
        MEDIA IS NOT NULL;

SELECT
    CPF,
    NOME,
    REPUTACAO
FROM
    VENDEDOR
ORDER BY
    REPUTACAO DESC;



/* CONSULTA 4 - Listar os usuário que são administradores e compradores, e não são vendedores, mostrando também as suas compras, caso existirem.*/

WITH 
    ADMIN_COMPR AS
    (
        SELECT
            A.CPF,
            A.NOME
        FROM
            ADMINISTRADOR A JOIN COMPRADOR C ON A.CPF = C.CPF
        MINUS
        (
            SELECT
                V.CPF,
                V.NOME
            FROM
                VENDEDOR V
        )
    ),
    VENDA_MIDIA AS
    (
        SELECT
            V.NOTA,
            M.ARTISTA,
            M.OBRA,
            M.SIGLA,
            V.VALOR,
            V.COMPRADOR
        FROM
            VENDA V JOIN MIDIA M ON V.MIDIA = M.ID
    )
SELECT
    AC.CPF,
    AC.NOME,
    VM.NOTA,
    VM.ARTISTA,
    VM.OBRA,
    VM.SIGLA,
    VM.VALOR
FROM
    ADMIN_COMPR AC LEFT JOIN VENDA_MIDIA VM ON AC.CPF = VM.COMPRADOR;



/* CONSULTA 5 - Para os vendedores que adicionaram pelos menos uma obra, listar a quantidade de obras, musicas que foram adicionadas por ele, a quantidade de vendas e o valor total recebido. */

WITH
    VENDEDOR_OBRAS AS
    (
        SELECT
            V.CPF,
            V.NOME,
            COUNT(V.CPF) AS QNT_OBRAS
        FROM
            VENDEDOR V JOIN ADICIONA A ON V.CPF = A.VENDEDOR
        GROUP BY
            V.CPF, V.NOME
    ),
    VENDEDOR_MUSICAS AS
    (
        SELECT
            V.CPF,
            V.NOME,
            COUNT(M.ID) AS QNT_MUSICAS
        FROM
            VENDEDOR V JOIN ADICIONA A ON V.CPF = A.VENDEDOR
                       JOIN MUSICA M ON A.ARTISTA = M.ARTISTA AND A.OBRA = M.OBRA
        GROUP BY
            V.CPF, V.NOME
    )
SELECT
    CPF,
    NOME,
    QNT_OBRAS,
    QNT_MUSICAS,
    COUNT(NOTA) AS QNT_VENDAS,
    SUM(VALOR) AS VALOR_RECEBIDO
FROM
    VENDEDOR_OBRAS NATURAL JOIN VENDEDOR_MUSICAS
                   LEFT JOIN VENDA ON VENDEDOR = CPF 
GROUP BY
    CPF, NOME, QNT_OBRAS, QNT_MUSICAS
ORDER BY
    CPF;



