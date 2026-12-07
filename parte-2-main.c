case 2 só chama listar_equipes pra mostrar todas as equipes ativas cadastradas.
        case 2: listar_equipes(equipes, ne); break;
        case 3: {
            int id = ler_numero("ID (0 para buscar pelo nome): "), i;
            if (id) i = indice_equipe(equipes, ne, id);
            else {
                char nome[TAM_NOME];
                ler_texto("Nome exato: ", nome, sizeof nome);
                i = buscar_equipe_nome(equipes, ne, nome);
            }
            if (i >= 0 && equipes[i].ativo)
                printf("%d | %s | %s | %s\n", equipes[i].id, equipes[i].nome, equipes[i].conferencia, equipes[i].divisao);
            else puts("Equipe nao encontrada.");
            break;
        }
        case 4: {
            int id = ler_numero("ID da equipe a alterar: ");
            Equipe e = ler_equipe(id);
            if (alterar_equipe(equipes, ne, id, e)) puts("Equipe alterada.");
            else puts("Equipe inexistente ou dados invalidos.");
            break;
        }
        case 5: {
            int id = ler_numero("ID da equipe a excluir: ");
            if (excluir_equipe(equipes, ne, id)) puts("Equipe inativada.");
            else puts("Equipe nao encontrada.");
            break;
        }