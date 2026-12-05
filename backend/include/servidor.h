/*
 * ============================================================================
 * Arquivo: servidor.h
 * Responsavel: Pedro Lucas (Pwdrinho)
 *
 * Resumo do que deve conter:
 * - Assinatura da funcao que sobe o micro-servidor HTTP em C (porta 8080)
 *   para expor os resultados dos algoritmos em JSON para o frontend.
 * ============================================================================
 */

#ifndef SERVIDOR_H
#define SERVIDOR_H

#include "grafo.h"

void executar_servidor(Grafo *g, int porta);

#endif
