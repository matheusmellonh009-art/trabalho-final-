case 10: {
            int id = ler_numero("ID da partida a excluir: ");
            if (excluir_partida(partidas, &np, id)) puts("Partida excluida.");
            else puts("Partida nao encontrada.");
            break;
        }
        case 11: mostrar_classificacao(equipes, ne, partidas, np); break;
        case 0: break;
        default: puts("Opcao invalida.");
        }
        if (opcao != 0 && !salvar_dados(equipes, ne, partidas, np)) puts("Erro ao gravar os arquivos.");
    } while (opcao != 0);
    if (!salvar_dados(equipes, ne, partidas, np)) puts("Erro ao gravar os arquivos.");
    else puts("Dados salvos. Ate logo.");
    return 0;
}