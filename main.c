/*TONCEA Andreea Catalina - 314CA*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//informatiile pt pagini
typedef struct page{
	int id;
	char url[50];
	char *description;
}page;

//nodurile stack-urilor
typedef struct stack_node{
    struct page *page;
    struct stack_node *next;
}stack_node;

//lista pt stack
typedef struct stack_list{
    struct stack_node* head;
    unsigned int size;
}stack_list;

typedef struct tab{
	int id;
	struct page *current_page;
	struct stack *backwardStack;
	struct stack *forwardStack;
}tab;

 //node-urile din lista simplu dublu inlantuita pt browser
typedef struct ll_node{
	struct tab *tab;
    struct ll_node  *next, *prev;
}ll_node;

//list pt browser
typedef struct tabList{
	struct ll_node  *head;
	int size;
}tabList;

//stack-urile pt tab-uri
typedef struct stack{
	struct stack_list *stack_list;
}stack;

typedef struct browser{
	struct tabList *list;
	struct tab *current;
}browser;

//structura pt a crea un stack
stack *create_stack()
{
    stack *st = calloc(1, sizeof(struct stack));
	st->stack_list = calloc(1, sizeof(struct stack_list));
	st->stack_list->head = NULL;
	st->stack_list->size = 0;
	return st;
}

//structura pt a crea pagina generica(cea cu acs.pub.ro)
page *create_first_page()
{
	page *first_page = calloc(1, sizeof(struct page));
	first_page->id = 0;
	strcpy(first_page->url, "https://acs.pub.ro/\n");
	first_page->description = malloc(strlen("Computer Science") + 1);
	strcpy(first_page->description, "Computer Science");
	return first_page;
}

//structura pt a crea browserul
void create_browser(browser *brows)
{
    //creez browserul + santinela
    brows->list = calloc(1, sizeof(struct tabList));
	brows->list->head = calloc(1, sizeof(struct ll_node));
    brows->list->head->tab = NULL;
    brows->list->head->next = brows->list->head;
    brows->list->head->prev = brows->list->head;

    //creez tab-ul 0
    tab *first_tab = calloc(1, sizeof(struct tab));
    ll_node *first = calloc(1, sizeof(struct ll_node));
    first->tab = first_tab;
    first_tab->id = 0;
    first->next = brows->list->head;
	first->prev = brows->list->head;
	brows->list->head->next = first;
	brows->list->head->prev = first;

	brows->current = first->tab;
    //creez pagina generica pt tab-ul 0
    brows->current->current_page = create_first_page();
	brows->current->forwardStack = create_stack();
	brows->current->backwardStack = create_stack();
    brows->list->size++;

}

//structura pt a crea un tab
void create_new_tab(browser *brows, int nr)
{
	//aloc noul tab
    tab *new_tab = calloc(1, sizeof(struct tab));
    ll_node *new_node = calloc(1, sizeof(struct ll_node));
    new_node->tab = new_tab;
    new_node->tab->id = nr;
	//leg noul tab de ultimul element al listei si de santinela
    ll_node *curr = brows->list->head->next;
    while (curr->next != brows->list->head)
        curr = curr->next;
    new_node->next = brows->list->head;
    new_node->prev = curr;
	curr->next = new_node;
	brows->list->head->prev = new_node;
    brows->current = new_node->tab;
    brows->list->size++;
	//creez pagina generica pt tab-ul nou
    brows->current->current_page = create_first_page();
	brows->current->forwardStack = create_stack();
	brows->current->backwardStack = create_stack();
}

//structura pt comanda "NEXT"
void next(browser *brows)
{
    ll_node *curr = brows->list->head->next;
    while (curr->tab->id != brows->current->id)
        curr = curr->next;
    if (curr->next == brows->list->head)
        curr = brows->list->head->next;
    else
        curr = curr->next;
    brows->current = curr->tab;
}

//structura pt comanda "PREV"
void prev(browser *brows)
{
    ll_node *curr = brows->list->head->next;
    while (curr->tab->id != brows->current->id)
        curr = curr->next;
    if (curr->prev == brows->list->head)
        curr = brows->list->head->prev;
    else
        curr = curr->prev;
    brows->current = curr->tab;
}

//structura pt comanda "PRINT"
void print(browser *brows, FILE *out)
{
    ll_node *curr = brows->list->head->next;
    while (curr->tab->id != brows->current->id)
        curr = curr->next;
    fprintf(out, "%d ", curr->tab->id);
    curr = curr->next;
    if (curr == brows->list->head)
        curr = curr->next;
    while (curr->tab->id != brows->current->id)
    {
        fprintf(out, "%d ", curr->tab->id);
        curr = curr->next;
        if (curr == brows->list->head)
            curr = curr->next;
    }
    fprintf(out, "\n%s\n", brows->current->current_page->description);

}

//structura pt comanda "OPEN"
void open(browser *brows, int id, FILE *out)
{
    ll_node *curr = brows->list->head->next;
    while (curr != brows->list->head && curr->tab->id != id)
        curr = curr->next;
    if (curr == brows->list->head) {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    brows->current = curr->tab;
}

//structura pt free-ul unei pagini
void free_page(page *page)
{
    free(page->description);
    free(page);
}

//structura pt free-ul unui stack
void free_stack(stack *st)
{
    stack_node *node = st->stack_list->head;
    while (node != NULL)
    {
        stack_node *aux = node;
        node = node->next;
        free_page(aux->page);
        free(aux);
    }
    free(st->stack_list);
    free(st);
}

//structura pt comanda "CLOSE"
void close(browser *brows, FILE *out)
{
    if (brows->current->id == 0)
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    ll_node *curr = brows->list->head->next;
    while (curr->tab->id != brows->current->id)
        curr = curr->next;
    brows->current = curr->prev->tab;
    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;
    brows->list->size--;
	//dau free la tot ce continea nodul inchis
    free(curr->tab->current_page->description);
    free(curr->tab->current_page);
    free_stack(curr->tab->forwardStack);
    free_stack(curr->tab->backwardStack);
    free(curr->tab);
    free(curr);
}

//structura pt adaugarea unui element in stiva
void stack_push(stack *stack, page *v)
{
    page *new_page = calloc(1, sizeof(struct page));
    stack_node *new_node = calloc(1, sizeof(struct stack_node));
    new_page->id = v->id;
    strcpy(new_page->url, v->url);
    new_page->description = (char*)malloc(strlen(v->description) + 1);
    strcpy(new_page->description, v->description);
    new_node->page = new_page;
    new_node->next = stack->stack_list->head;
    stack->stack_list->head = new_node;
    stack->stack_list->size++;
}

//structura pt eliminarea unui element din stiva
stack_node *stack_pop(stack *stack, FILE *out)
{
    if (stack->stack_list->size == 0)
    {
        fprintf(out, "403 Forbidden\n");
        return NULL;
    }
    stack_node *node = stack->stack_list->head;
    stack->stack_list->head = node->next;
    stack->stack_list->size--;
    node->next = NULL;
    return node;
}

//structura pt comanda "PAGE"
void open_page(browser *brows, page *v, FILE *out)
{
	//adaug pagina curenta in stack-ul backward
    stack_push(brows->current->backwardStack, brows->current->current_page);

    brows->current->current_page->id = v->id;
    free(brows->current->current_page->description);
    brows->current->current_page->description = (char*)malloc(strlen(v->description) + 1);
    strcpy(brows->current->current_page->description, v->description);
    strcpy(brows->current->current_page->url, v->url);
	//elimin nodurile din stiva forward
    while (brows->current->forwardStack->stack_list->size > 0)
    {
        stack_node *node = stack_pop(brows->current->forwardStack, out);
        free_page(node->page);
        free(node);
    }
}

//structura pt comanda "BACKWARD"
void backward(browser *brows,FILE *out)
{
    if (brows->current->backwardStack->stack_list->size == 0)
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
	//adaug pagina curenta in stack-ul forward
    stack_push(brows->current->forwardStack, brows->current->current_page);
	//scot ultima pagina din stiva backward si o setez ca pagina curenta
    stack_node *node = stack_pop(brows->current->backwardStack, out);
    free_page(brows->current->current_page);
    brows->current->current_page = node->page;
    free(node);
}

//structura pt comanda "FORWARD"
void forward(browser *brows, FILE * out)
{
    if (brows->current->forwardStack->stack_list->size == 0)
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
	//adaug pagina curenta in stack-ul backward
    stack_push(brows->current->backwardStack, brows->current->current_page);
	//scot ultima pagina din stiva forward si o setez ca pagina curenta
    stack_node *node = stack_pop(brows->current->forwardStack, out);
    free_page(brows->current->current_page);
    brows->current->current_page = node->page;
    free(node);
}

//structura pt comanda "PRINT_HISTORY"
void print_history(browser *brows, int id, FILE *out)
{
    ll_node *node = brows->list->head->next;
    while (node != brows->list->head && node->tab->id != id)
        node = node->next;
    if (node == brows->list->head)
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    while (node->tab->id != id)
        node = node->next;
	//creez un stack auxiliar pt afisarea stivei forward
    stack *aux_stack = create_stack();
    if (node->tab->forwardStack->stack_list->size != 0)
    {
		//rastorn elementele din stack-ul forward in cel auxiliar
        while (node->tab->forwardStack->stack_list->size > 0)
        {
            stack_node *temp = stack_pop(node->tab->forwardStack, out);
            stack_push(aux_stack, temp->page);
            free_page(temp->page);
            free(temp);
        }
		//scot cate un element din stiva auxiliara si il afisez
		//il adaug inapoi in stiva forward
        while (aux_stack->stack_list->size > 0)
        {
            stack_node *temp = stack_pop(aux_stack, out);
            fprintf(out, "%s", temp->page->url);
            stack_push(node->tab->forwardStack, temp->page);
            free_page(temp->page);
            free(temp);
        }
    }
    fprintf(out, "%s", node->tab->current_page->url);
	//afisez elementele stack-ului backward
    if (node->tab->backwardStack->stack_list->size != 0)
    {
        stack_node *node2 = node->tab->backwardStack->stack_list->head;
        while (node2 != NULL)
        {
            fprintf(out, "%s", node2->page->url);
            node2 = node2->next;
        }
    }
    free_stack(aux_stack);

}

//structura pt free-ul unui tab
void free_tab(tab *tab)
{
    free_page(tab->current_page);
    free_stack(tab->forwardStack);
    free_stack(tab->backwardStack);
    free(tab);
}

//structura pt free-ul browserului
void free_browser_list(browser *brows)
{
    ll_node *node = brows->list->head->next;
    while (node != brows->list->head)
    {
        ll_node *aux = node;
        node = node->next;
        free_tab(aux->tab);
        free(aux);
    }
    free(brows->list->head);
    free(brows->list);
    free(brows);
}

int main(void)
{
    int i, n, m, nr = 0;
	char descript[500], command[100];
    FILE *in = fopen("tema1.in", "rt");
	FILE *out = fopen("tema1.out", "wt");
	if (in == NULL || out == NULL)
		return 1;
    fscanf(in, "%d", &n);
    browser *brows = calloc(1, sizeof(struct browser));
	create_browser(brows);
	page *v = calloc(n, sizeof(struct page));
	for (i = 0; i < n; i++)
	{
		fscanf(in, "%d", &(&v[i])->id);
		fgetc(in);
		fgets((&v[i])->url, 50, in);
		fgets(descript, 100, in);
        descript[strcspn(descript, "\n")] = 0;
		(&v[i])->description = malloc(strlen(descript) + 1);
		strcpy((&v[i])->description, descript);
	}
	fscanf(in, "%d", &m);
	fgetc(in);
	for (i = 0; i < m; i++)
	{
		fscanf(in, "%s", command);
		if (strstr(command, "NEW_TAB"))
			{
                nr++;
                create_new_tab(brows, nr);
            }
		else if (strstr(command, "OPEN")) {
			int id;
            fscanf(in, "%d", &id);
			open(brows, id, out);
		} else if (strstr(command, "NEXT"))
			next(brows);
		else if (strstr(command, "PREV"))
			prev(brows);
		else if (strstr(command, "PRINT") && !strstr(command, "PRINT_HISTORY"))
			print(brows, out);
        else if (strstr(command, "CLOSE"))
            close(brows, out);
        else if (strstr(command, "PAGE"))
        {
            int id;
            fscanf(in, "%d", &id);
            if (n == 0)
                fprintf(out, "403 Forbidden\n");
            else
            {
                int j;
				//verific daca am o pagina cu acel id
                for (j = 0; j < n; j++)
                    if ((&v[j])->id == id)
                    {
                        open_page(brows, &v[j], out);
                        j = n + 2;
                    }
                if (j == n)
                    fprintf(out, "403 Forbidden\n");
            }

        }
        else if (strstr(command, "FORWARD"))
            forward(brows, out);
        else if (strstr(command, "BACKWARD"))
            backward(brows, out);
        else if (strstr(command, "PRINT_HISTORY"))
        {
            int id;
            fscanf(in, "%d", &id);
            if ((n == 0 || id > nr) && id != 0)
                fprintf(out, "403 Forbidden\n");
            else
                print_history(brows, id, out);
        }
        fgetc(in);
	}
    for (i = 0; i < n; i++)
        free((&v[i])->description);
    free(v);
    free_browser_list(brows);
    fclose(in);
    fclose(out);
    return 0;
}
