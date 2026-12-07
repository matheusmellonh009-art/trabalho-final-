case 6: {
            int id = ler_numero("ID da partida: ");
            Partida p = ler_partida(id);
            if (np >= MAX_PARTIDAS || indice_partida(partidas, np, id) >= 0 || !partida_valida(p, equipes, ne))
                puts("Dados invalidos/duplicados ou limite atingido.");
            else if (cadastrar_partida(partidas, &np, p)) puts("Partida cadastrada.");
            break;
        }
        case 7: listar_partidas(partidas, np, equipes, ne); break;
        case 8: {
            int i = indice_partida(partidas, np, ler_numero("ID da partida: "));
            if (i < 0) puts("Partida nao encontrada.");
            else printf("%d | %s | %s %d x %d %s | %s\n", partidas[i].id, partidas[i].data,
                        nome_equipe(equipes, ne, partidas[i].casa), partidas[i].pontos_casa,
                        partidas[i].pontos_visitante, nome_equipe(equipes, ne, partidas[i].visitante),
                        partidas[i].realizada ? "Finalizada" : "Agendada");
            break;
        }
        case 9: {
            int id = ler_numero("ID da partida a alterar: ");
            Partida p = ler_partida(id);
            if (!partida_valida(p, equipes, ne) || !alterar_partida(partidas, np, id, p))
                puts("Partida inexistente ou dados invalidos.");
            else puts("Partida alterada.");
            break;
        }