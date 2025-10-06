#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define NMAX 55

//macro to check for alloc errors
#define DIE(assertion, call_description)  \
	do {                                   \
		if (assertion) {                   \
			fprintf(stderr, "(%s, %d): ", \
					__FILE__, __LINE__);  \
			perror(call_description);     \
			exit(errno);                  \
		}                                 \
	} while (0)

typedef struct page {
	int id;
	char url[NMAX];
	char *description;
} page;

typedef struct page_node {
	page *p;  // pointer to page structure
	struct page_node *next;
} page_node;

typedef struct stack {
	page_node *top;  // top of the stack
} stack;

typedef struct tab {
	int id;
	page *currentpage;
	stack *backwardstack;
	stack *forwardstack;
} tab;

typedef struct tab_node {
	tab *t;
	struct tab_node *prev;
	struct tab_node *next;
} tab_node;

typedef struct {
	tab_node *sentinel;// sentinel node
	int lastid;
} tab_list;

typedef struct {
	tab_node *current;
	tab_list list;
} browser;

// initialize an empty stack
void init_stack(stack *s) {
	s->top = NULL;
}

// push a page onto the stack
void push(stack *s, page *p) {
	page_node *node = malloc(sizeof(page_node));
	DIE(!node, "malloc failed");
	node->p = p;
	node->next = s->top;
	s->top = node;
}

// pop a page from the stack
page* pop(stack *s) {
	if (!s->top)
		return NULL;  // stack is empty
	page_node *node = s->top;
	page *p = node->p;
	s->top = node->next;  // update top to the next node
	free(node);
	return p;
}

// clear the stack
void clear_stack(stack *s) {
	while (s->top) {
		page_node *tmp = s->top;
		s->top = tmp->next;
		free(tmp);  // free each node
	}
}

void free_stack(stack *s) {
	clear_stack(s);
	free(s);  // free the stack
}

// create a new page
void create_page(page *p, int id, const char *url, const char *descriere) {
	p->id = id;
	strcpy(p->url, url);
	p->description = malloc(strlen(descriere) + 1);
	DIE(!p->description, "malloc failed");
	memcpy(p->description, descriere, strlen(descriere) + 1);
}

// create default page
void create_default_page(page *p) {
	p->id = 0;
	strcpy(p->url, "https://acs.pub.ro/");
	p->description = strdup("Computer Science");
}

// initialize a new tab
void init_tab(tab *t, int id, page *default_page) {
	t->id = id;
	t->currentpage = default_page;
	t->backwardstack = malloc(sizeof(stack));
	DIE(!t->backwardstack, "malloc failed");
	t->forwardstack = malloc(sizeof(stack));
	DIE(!t->forwardstack, "malloc failed");
	init_stack(t->backwardstack);
	init_stack(t->forwardstack);
}

// initialize the tab list
void init_tab_list(tab_list *list, page *default_page) {
	list->sentinel = malloc(sizeof(tab_node));  // sentinel node
	DIE(!list->sentinel, "malloc failed");
	tab_node *node = malloc(sizeof(tab_node));
	node->t = malloc(sizeof(tab));
	DIE(!node, "malloc failed");
	init_tab(node->t, 0, default_page);  // initialize the default tab
	node->next = node->prev = list->sentinel;  // link the node to sentinel
	list->sentinel->next = list->sentinel->prev = node;
	list->lastid = 0;  // set the last tab id to 0
}

// initialize the browser
void init_browser(browser *b, page *default_page) {
	init_tab_list(&b->list, default_page);  // initialize the tab list
	b->current = b->list.sentinel->next;
}

// create a new tab in the browser
void new_tab(browser *b, page *default_page) {
	tab *t = malloc(sizeof(tab));
	DIE(!t, "malloc failed");
	init_tab(t, ++b->list.lastid, default_page);  // increment tab id
	tab_node *node = malloc(sizeof(tab_node));
	DIE(!node, "malloc failed");
	node->t = t;
	node->prev = b->list.sentinel->prev;
	node->next = b->list.sentinel;
	b->list.sentinel->prev->next = node;  // link the new node to the list
	b->list.sentinel->prev = node;
	b->current = node;  // set the current tab to the new tab
}

// open an existing tab by its id
int open_tab(browser *b, int idtab) {
	tab_node *n = b->list.sentinel->next;
	while (n != b->list.sentinel) {
		if (n->t->id == idtab) {
			b->current = n;  // set the current tab to the found tab
			return 0;  // successfully opened the tab
		}
		n = n->next;
	}
	return -1;  // tab not found
}

// close the current tab
int close_tab(browser *b) {
	if (b->current == b->list.sentinel->next)
		return -1;  // prevent closing the first tab
	tab_node *curr = b->current;
	tab_node *prev = curr->prev, *next = curr->next;
	free_stack(curr->t->backwardstack);
	free_stack(curr->t->forwardstack);
	free(curr->t);  // free the tab
	free(curr);  // free the tab node
	prev->next = next;
	next->prev = prev;
	// set the new current tab
	b->current = prev != b->list.sentinel ? prev : b->list.sentinel->prev;
	return 0;
}

// navigate to the next tab
void next_tab(browser *b) {
	b->current = b->current->next == b->list.sentinel ? b->list.sentinel->next : b->current->next;
}

// navigate to the previous tab
void prev_tab(browser *b) {
	b->current = b->current->prev == b->list.sentinel ? b->list.sentinel->prev : b->current->prev;
}

// open a page in the current tab
int open_page(browser *b, page *pages, int idpage, int nrpages) {
	int i;
	for (i = 0; i <= nrpages; i++) {
		if (pages[i].id == idpage)
			break;  // find the page by id
	}
	if (i > nrpages)
		return -1;  // page not found
	push(b->current->t->backwardstack, b->current->t->currentpage);
	b->current->t->currentpage = &pages[i];  // update the current page
	clear_stack(b->current->t->forwardstack);
	return 0;
}

// navigate to the previous page in history
int backward(browser *b) {
	page *prev_page = pop(b->current->t->backwardstack);
	if (!prev_page)
		return -1;  // no page in backward stack
	push(b->current->t->forwardstack, b->current->t->currentpage);
	b->current->t->currentpage = prev_page;  // new current page
	return 0;
}

// navigate to the next page in history
int forward(browser *b) {
	page *next_page = pop(b->current->t->forwardstack);
	if (!next_page)
		return -1;  // no page in forward stack
	push(b->current->t->backwardstack, b->current->t->currentpage);
	b->current->t->currentpage = next_page;  // set the next page as the current page
	return 0;
}

// print information about the open tabs
void print_tabs(browser *b, FILE *out) {
	fprintf(out, "%d", b->current->t->id);  // print current tab id
	tab_node *n = b->current->next;
	while (n != b->current) {
		if (n != b->list.sentinel) fprintf(out, " %d", n->t->id);  // print other ids
		n = n->next;
	}
	// print the current page description
	fprintf(out, "\n%s\n", b->current->t->currentpage->description);
}

// print the history of visited pages for a specific tab
void print_history(browser *b, FILE *out, int idtab) {
	tab_node *n = b->list.sentinel->next;
	while (n != b->list.sentinel && n->t->id != idtab)
		n = n->next;

	if (n == b->list.sentinel) {
		fprintf(out, "403 Forbidden\n");
		return;
	}

	// forward stack (in reverse order)
	page_node *f = n->t->forwardstack->top;
	page_node *temp = NULL;

	while (f) {
		page_node *temp_node = malloc(sizeof(page_node));
		DIE(!temp_node, "malloc failed in print_history");
		temp_node->p = f->p;
		temp_node->next = temp;
		temp = temp_node;
		f = f->next;
	}

	page_node *reversed_f = temp;
	while (reversed_f) {
		fprintf(out, "%s\n", reversed_f->p->url);  // print the URL
		reversed_f = reversed_f->next;
	}
	//free temp array
	while (temp) {
		page_node *temp_node = temp;
		temp = temp->next;
		free(temp_node);
	}
	// current page
	fprintf(out, "%s\n", n->t->currentpage->url);

	// backward stack
	page_node *back = n->t->backwardstack->top;
	while (back) {
		fprintf(out, "%s\n", back->p->url);
		back = back->next;
	}

}

// free all allocated memory for the browser
void free_browser(browser *b) {
	tab_node *curr = b->list.sentinel->next;
	while (curr != b->list.sentinel) {
		tab_node *next = curr->next;
		if (curr->t) {
			free_stack(curr->t->backwardstack);
			free_stack(curr->t->forwardstack);
			free(curr->t);
		}
		free(curr);
		curr = next;
	}
	free(b->list.sentinel);
}

int main(void) {
	FILE *in = fopen("tema1.in", "r");
	FILE *out = fopen("tema1.out", "w");

	int nrpages, nrcommands;
	fscanf(in, "%d\n", &nrpages);
	page *pages = calloc(nrpages + 1, sizeof(page));
	DIE(!pages, "malloc failed");

	for (int i = 1; i <= nrpages; i++) {
		int id;
		char url[NMAX], descriere[1000];
		fscanf(in, "%d\n", &id);
		fscanf(in, "%s\n", url);
		fscanf(in, " %[^\n]\n", descriere);
		create_page(&pages[i], id, url, descriere);
	}
	//page 0
	create_default_page(&pages[0]);

	browser b;
	init_browser(&b, &pages[0]);

	fscanf(in, "%d\n", &nrcommands);
	char command[NMAX];

	for (int i = 0; i < nrcommands; i++) {
		fscanf(in, "%s\n", command);
		if (strstr(command, "NEW_TAB")) {
			new_tab(&b, &pages[0]);
		} else if (strstr(command, "OPEN")) {
			int idtab;
			fscanf(in, "%d\n", &idtab);
			if (open_tab(&b, idtab) == -1)
				fprintf(out, "403 Forbidden\n");
		} else if (strstr(command, "CLOSE")) {
			if (close_tab(&b) == -1)
				fprintf(out, "403 Forbidden\n");
		} else if (strstr(command, "PAGE")) {
			int idpage;
			fscanf(in, "%d\n", &idpage);
			if (open_page(&b, pages, idpage, nrpages) == -1)
				fprintf(out, "403 Forbidden\n");
		} else if (strstr(command, "NEXT")) {
			next_tab(&b);
		} else if (strstr(command, "PREV")) {
			prev_tab(&b);
		} else if (strstr(command, "FORWARD")) {
			if (forward(&b) == -1)
				fprintf(out, "403 Forbidden\n");
		} else if (strstr(command, "BACKWARD")) {
			if (backward(&b) == -1)
				fprintf(out, "403 Forbidden\n");
		} else if (strstr(command, "PRINT_HISTORY")) {
			int idtab;
			fscanf(in, "%d\n", &idtab);
			print_history(&b, out, idtab);
		} else if (strstr(command, "PRINT")) {
			print_tabs(&b, out);
		}
	}
	//free browser and pages
	free_browser(&b);
	for (int i = 0; i <= nrpages; i++) {
		free(pages[i].description);
	}
	free(pages);

	fclose(in);
	fclose(out);
	return 0;
}