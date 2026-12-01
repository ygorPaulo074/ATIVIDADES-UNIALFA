Exercício 4 – Sistema de navegação em um campus universitário
Uma universidade deseja desenvolver um sistema de navegação para auxiliar
estudantes e visitantes a encontrar o caminho entre diferentes locais do campus.
Cada local será representado por um vértice do grafo, como:
• Biblioteca;
• Restaurante universitário;
• Bloco de salas;
• Laboratório;
• Secretaria;
• Estacionamento.
As passagens entre os locais serão representadas por arestas. Cada passagem
possui uma distância em metros.
O sistema deverá utilizar um grafo não direcionado e ponderado para representar o
campus.
Desenvolva um programa que permita:

1. Cadastrar os locais existentes no campus. - OK

2. Registrar passagens entre os locais, informando a distância em metros. - OK

3. Exibir o grafo utilizando matriz ou lista de adjacência. - OK

4. Verificar se todos os locais do campus estão conectados, utilizando busca em
profundidade (DFS) ou busca em largura (BFS). - OK

5. Identificar e exibir todos os locais que podem ser alcançados a partir de um
local inicial informado pelo usuário. - OK

6. Encontrar o caminho com a menor quantidade de passagens entre dois
locais, utilizando BFS. - OK

7. Exibir o caminho encontrado, indicando a sequência de locais que deverão
ser percorridos. - OK

Requisitos:
• O grafo deverá representar conexões bidirecionais.
• O programa deverá identificar corretamente locais que não possuem conexão
com o restante do campus.
• Para o cálculo do caminho com menor quantidade de passagens, cada aresta
deverá ser considerada com o mesmo custo.