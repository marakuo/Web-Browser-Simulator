#ifndef WEB_BROWSER_SIMULATOR_BROWSER_H
#define WEB_BROWSER_SIMULATOR_BROWSER_H

#include "tabs.h"


int visit(TabList *t, const char *url);

int goBack(TabList *t);

int goForward(TabList *t);

#endif //WEB_BROWSER_SIMULATOR_BROWSER_H
