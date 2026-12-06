#include <stdio.h>
#include <math.h>
#include "conversor.h"

int quase_igual(double a, double b) {
    return fabs(a - b) < 0.001;
}

int main() {
    int falhas = 0;
    FILE *xml = fopen("test-results.xml", "w");

    int t1 = quase_igual(celsius_para_fahrenheit(0.0), 32.0) &&
             quase_igual(celsius_para_fahrenheit(100.0), 212.0);
    if (!t1) falhas++;

    int t2 = quase_igual(fahrenheit_para_celsius(32.0), 0.0) &&
             quase_igual(fahrenheit_para_celsius(212.0), 100.0);
    if (!t2) falhas++;

    if (xml) {
        fprintf(xml, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        fprintf(xml, "<testsuite name=\"ConversorTests\" tests=\"2\" failures=\"%d\">\n", falhas);
        fprintf(xml, "  <testcase name=\"testCelsiusParaFahrenheit\" classname=\"ConversorTest\"%s\n",
                t1 ? "/>" : ">\n    <failure message=\"Erro na conversao C para F\"/>\n  </testcase>");
        fprintf(xml, "  <testcase name=\"testFahrenheitParaCelsius\" classname=\"ConversorTest\"%s\n",
                t2 ? "/>" : ">\n    <failure message=\"Erro na conversao F para C\"/>\n  </testcase>");
        fprintf(xml, "</testsuite>\n");
        fclose(xml);
    }

    if (falhas > 0) {
        printf("FALHA: %d caso(s) de teste falharam.\n", falhas);
        return 1;
    }

    printf("SUCESSO: Todos os 2 casos de teste passaram!\n");
    return 0;
}
