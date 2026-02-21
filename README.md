# Super Trunfo de Países (C)

Programa em C para cadastrar cartas do jogo Super Trunfo de Países, com entrada e exibição de informações básicas das cidades/países, uso de operadores matemáticos e operadores relacionais com modificadores de tipo.

## Critérios atendidos

1. **Cadastro e exibição** – Entrada e exibição de informações básicas das cartas (país, capital, população, área, PIB, ano de fundação).
2. **Operadores matemáticos** – Soma e média de atributos, cálculo de densidade (população/área) e PIB per capita.
3. **Operadores relacionais e modificadores de tipo** – Comparação entre cartas (>, <, ==) para jogar rodadas; uso de `unsigned long`, `unsigned int`, `const` e `double`.

## Como compilar

**Com GCC (MinGW, etc.):**
```bash
gcc -o super_trunfo super_trunfo.c -Wall
```

**Com MSVC (Developer Command Prompt):**
```bash
cl super_trunfo.c /Fe:super_trunfo.exe
```

## Como executar

```bash
./super_trunfo     # Linux/Mac
super_trunfo.exe   # Windows
```

## Menu

- **1** – Cadastrar nova carta (país, capital, população, área, PIB, ano).
- **2** – Exibir todas as cartas (informações básicas).
- **3** – Estatísticas (somas, médias, densidade, PIB per capita).
- **4** – Jogar uma rodada: escolher duas cartas e um critério (população, área, PIB ou ano); quem tiver o maior valor vence (no critério “ano”, o mais antigo vence).
- **0** – Sair.

## Estrutura da carta

Cada carta contém: país, capital, população (`unsigned long`), área (km²), PIB (bilhões USD), ano de fundação (`unsigned int`).
