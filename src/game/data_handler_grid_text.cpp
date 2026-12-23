// DataHandler: the grid edge flags as text, for the debug output.
#include <string.h>
#include <game/data_handler.h>

void DataHandler::FormatGridEdges(char* pcBuffer, unsigned char ucEdges) {
    strcpy(pcBuffer, "[ ");
    if (ucEdges & 4) strcat(pcBuffer, "L ");
    if (ucEdges & 8) strcat(pcBuffer, "R ");
    if (ucEdges & 1) strcat(pcBuffer, "T ");
    if (ucEdges & 2) strcat(pcBuffer, "B ");
    if (ucEdges & 0x10) strcat(pcBuffer, "TL ");
    if (ucEdges & 0x40) strcat(pcBuffer, "TR ");
    if (ucEdges & 0x20) strcat(pcBuffer, "BL ");
    if (ucEdges & 0x80) strcat(pcBuffer, "BR ");
    strcat(pcBuffer, "]");
}
