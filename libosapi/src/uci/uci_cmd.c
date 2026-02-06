#include <uci.h>
#include "uci_cmd.h"


static int uci_set_unit(char *name, char *value, bool commit)
{
	int ret = -1;	
	char buffer[MAX_UCI_BUF] = {0};
	struct uci_ptr ptr = {0};	
    struct uci_context *ctx = NULL;
	
	if (!name || !value)
	{
		LOG(DLOG_ERR, "wrong para!");
		goto out;
	}
	ctx = uci_alloc_context();
	if (!ctx) {
		LOG(DLOG_ERR,"alloc context error.\n");
		goto out;
    }
	sprintf(buffer, "%s=%s", name, value);
	if(uci_lookup_ptr(ctx, &ptr, buffer, true) != UCI_OK) {
		LOG(DLOG_ERR, "uci_lookup_ptr failed, config file:%s", name);
		goto out; 
	}
	if (UCI_OK != (ret = uci_set(ctx, &ptr)))
	{
		LOG(DLOG_ERR, "uci_set failed, config file:%s", name);
		goto out;
	}
	if (UCI_OK != (ret = uci_save(ctx, ptr.p)))
	{
		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
		goto out;
	}
	if(commit)
	{
		if (UCI_OK != (ret = (uci_commit(ctx, &ptr.p, false))))
    	{
    		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
    		goto out;
    	}
		if (ptr.p) uci_unload(ctx, ptr.p);	
	}

out:	
    if(ctx) uci_free_context(ctx);	
	return ret;
}

static int uci_get_unit(char *name, char *value)
{
	int ret = -1;
	bool sep = false;
	char buffer[128] = {0};	
	struct uci_ptr ptr = {0};	
    struct uci_element *e = NULL;
    struct uci_context *ctx = NULL;

    if(!name || !value) {
		LOG(DLOG_ERR, "wrong para!");		
		goto out;
    }
	value[0] = '\0';	
	ctx = uci_alloc_context();
	if (!ctx) {
		LOG(DLOG_ERR,"alloc context error.\n");
		goto out;
    }

	sprintf(buffer, "%s", name);	
	if(uci_lookup_ptr(ctx, &ptr, buffer, true) != UCI_OK) {
		LOG(DLOG_ERR, "uci_lookup_ptr failed, config file:%s", name);
		goto out; 
	}
	if(ptr.value) goto out;
    e = ptr.last;
    if (!(ptr.flags & UCI_LOOKUP_COMPLETE)) {
        ctx->err = UCI_ERR_NOTFOUND;
		//LOG(DLOG_ERR, "uci_lookup %s failed, not found!", name);
        goto out;
    }
    switch(e->type) {
        case UCI_TYPE_SECTION:
            sprintf(value, "%s", ptr.s->type);
            break;
        case UCI_TYPE_OPTION:
            switch(ptr.o->type) {
                case UCI_TYPE_STRING:
                    sprintf(value, "%s", ptr.o->v.string);
                    break;
                case UCI_TYPE_LIST:
                    uci_foreach_element(&ptr.o->v.list, e) {
						strcat(value, sep ? " " : "");
                        strcat(value, e->name);
						sep = true;
                    }
                    break;
                default:
                    break;
            }
            break;
		default:
            break;
    }
	ret = 0;
out:
    if(ctx) uci_free_context(ctx);		
	return ret;
}

static int uci_del_unit(char *name, int commit)
{
	int ret = -1;	
	int dummy = 0;
	char buffer[128] = {0};		
	struct uci_ptr ptr = {0};	
    struct uci_context *ctx = NULL;
	
	if (!name)
	{
		LOG(DLOG_ERR, "wrong para!");
		goto out;
	}
	ctx = uci_alloc_context();
	if (!ctx) {
		LOG(DLOG_ERR,"alloc context error.\n");
		goto out;
    }
	sprintf(buffer, "%s", name);		
	if(uci_lookup_ptr(ctx, &ptr, buffer, true) != UCI_OK) {
		LOG(DLOG_ERR, "uci_lookup_ptr failed, config file:%s", name);
		goto out; 
	}
	if (ptr.value && !sscanf(ptr.value, "%d", &dummy)) {
		//LOG(DLOG_ERR, "uci_lookup_ptr failed, config file:%s", name);
		ret = 0;
		goto out;	
	}
	if (UCI_OK != (ret = uci_delete(ctx, &ptr)))
	{
		//LOG(DLOG_ERR, "uci_delete failed, config file:%s", name);
		goto out;
	}
	if (UCI_OK != (ret = uci_save(ctx, ptr.p)))
	{
		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
		goto out;
	}
	if(commit)
	{
		if (UCI_OK != (ret = (uci_commit(ctx, &ptr.p, false))))
    	{
    		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
    		goto out;
    	}
		if (ptr.p) uci_unload(ctx, ptr.p);	
	}	
out:
    if(ctx) uci_free_context(ctx);			
	return ret;
}

static int uci_add_unit(const char *config, const char *section, bool commit)
{
	int ret = -1;
	struct uci_package *p = NULL;
	struct uci_section *s = NULL;
    struct uci_context *ctx = NULL;

    if (!config || !section)
	{
		LOG(DLOG_ERR, "wrong para");
        goto out;
	}
	ctx = uci_alloc_context();
	if (!ctx) {
		LOG(DLOG_ERR,"alloc context error.\n");
		goto out;
    }
	if(UCI_OK != (ret = uci_load(ctx, config, &p)))
	{
		LOG(DLOG_ERR, "uci_load failed, config file:%s", config);
		goto out;
	}
	if(UCI_OK != (ret = uci_add_section(ctx, p, section, &s)))
	{
		LOG(DLOG_ERR, "uci_add_section failed, section :%s", section);
		goto out;
	}
	if (UCI_OK != (ret = uci_save(ctx, p)))
	{
		LOG(DLOG_ERR, "uci_save failed, config file:%s", config);
		goto out;
	}	
	if(commit)
	{
		if (UCI_OK != (ret = (uci_commit(ctx, &p, false))))
    	{
    		LOG(DLOG_ERR, "uci_commit failed, config file:%s", config);
    		goto out;
    	}
	    if (p) uci_unload(ctx, p);
	}	
	LOG(DLOG_INFO,"add section name = %s", s->e.name);
out:
    if(ctx) uci_free_context(ctx);				
	return ret;
}


static int uci_dellist_unit(char *name, char *value, bool commit)
{
	int ret = -1;	
	char buffer[MAX_UCI_BUF] = {0};
	struct uci_ptr ptr = {0};	
    struct uci_context *ctx = NULL;
	
	if (!name || !value)
	{
		LOG(DLOG_ERR, "wrong para!");
		goto out;
	}
	ctx = uci_alloc_context();
	if (!ctx) {
		LOG(DLOG_ERR,"alloc context error.\n");
		goto out;
    }
	sprintf(buffer, "%s=%s", name, value);
	if(uci_lookup_ptr(ctx, &ptr, buffer, true) != UCI_OK) {
		LOG(DLOG_ERR, "uci_lookup_ptr failed, config file:%s", name);
		goto out; 
	}
	if (UCI_OK != (ret = uci_del_list(ctx, &ptr)))
	{
		LOG(DLOG_ERR, "uci_set failed, config file:%s", name);
		goto out;
	}
	if (UCI_OK != (ret = uci_save(ctx, ptr.p)))
	{
		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
		goto out;
	}
	if(commit)
	{
		if (UCI_OK != (ret = (uci_commit(ctx, &ptr.p, false))))
    	{
    		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
    		goto out;
    	}
		if (ptr.p) uci_unload(ctx, ptr.p);	
	}

out:	
    if(ctx) uci_free_context(ctx);	
	return ret;
}

static int uci_addlist_unit(char *name, char *value, bool commit)
{
	int ret = -1;	
	char buffer[MAX_UCI_BUF] = {0};
	struct uci_ptr ptr = {0};	
    struct uci_context *ctx = NULL;
	
	if (!name || !value)
	{
		LOG(DLOG_ERR, "wrong para!");
		goto out;
	}
	ctx = uci_alloc_context();
	if (!ctx) {
		LOG(DLOG_ERR,"alloc context error.\n");
		goto out;
    }
	sprintf(buffer, "%s=%s", name, value);
	if(uci_lookup_ptr(ctx, &ptr, buffer, true) != UCI_OK) {
		LOG(DLOG_ERR, "uci_lookup_ptr failed, config file:%s", name);
		goto out; 
	}
	if (UCI_OK != (ret = uci_add_list(ctx, &ptr)))
	{
		LOG(DLOG_ERR, "uci_set failed, config file:%s", name);
		goto out;
	}
	if (UCI_OK != (ret = uci_save(ctx, ptr.p)))
	{
		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
		goto out;
	}
	if(commit)
	{
		if (UCI_OK != (ret = (uci_commit(ctx, &ptr.p, false))))
    	{
    		LOG(DLOG_ERR, "uci_save failed, config file:%s", name);
    		goto out;
    	}
		if (ptr.p) uci_unload(ctx, ptr.p);	
	}

out:	
    if(ctx) uci_free_context(ctx);	
	return ret;
}

int uci_commit_config(char *config)
{
	int ret = -1;
	struct uci_ptr ptr = {0};
    struct uci_context *ctx = NULL;
	
	if(!config) {
		LOG(DLOG_ERR, "wrong para!");		
		goto out;
    }
	ctx = uci_alloc_context();
	if (!ctx) {
		LOG(DLOG_ERR,"alloc context error.\n");
		goto out;
    }
	if (uci_lookup_ptr(ctx, &ptr, config, true) != UCI_OK) {
		LOG(DLOG_ERR, "uci_lookup_ptr failed, config file:%s", config);
		goto out; 
	}
    if (uci_commit(ctx, &ptr.p, false) != UCI_OK) {
		LOG(DLOG_ERR, "uci_commit failed, config file:%s", config);
		goto out;
    }
	sync();
	ret = 0;
out:
    if(ctx) uci_free_context(ctx);					
    return ret;
}

int uci_set_value(char *name, char *value, bool commit) 
{
    return uci_set_unit(name, value, commit);
}

int uci_get_value(char *name, char *value)
{
	return uci_get_unit(name, value);
}

int uci_del_value(char *name, bool commit)
{
	return uci_del_unit(name, commit);
}

int uci_del_list_value(char *name,char *value, bool commit)
{
	return uci_dellist_unit(name, value, commit);
}

#if 0
int uci_set_list_value(char *name,char *value, char *tok, bool commit)
{
	int ret = -1;
	char *p = NULL;
	char *str = NULL;
	
	if(tok == NULL)
		return uci_addlist_unit(name, value, commit);
	
	uci_set_unit(name, "", commit);
	str = strdup(value);
	p = strtok(str, tok);
    LOG(DLOG_ERR, "value = %s, p =%s \n", value, p);
	while(p) {
		if(p) ret = uci_addlist_unit(name, p, commit);
        LOG(DLOG_ERR, "p =%s \n", p);
		if(ret) goto out;
		p = strtok(NULL, tok);
	}
out:
	safe_free(str);
	return ret;
}
#endif
int uci_set_list_value(char *name, char *value, char *tok, bool commit)
{
	int ret = -1;
	char *token = NULL;
	char *str = NULL;
	
	if(tok == NULL)
		return uci_addlist_unit(name, value, commit);
	
	uci_set_unit(name, "", commit);
	str = strdup(value);
    while ((token = strsep(&str, tok)) != NULL) {
        if(token[0]) ret = uci_addlist_unit(name, token, commit);
		if(ret) goto out;
    }
out:
	safe_free(str);
	return ret;
}

int uci_del_sect(char *name, bool commit)
{
	return uci_del_unit(name, commit);
}

int uci_add_sect(char *config, char *section, char *name, bool commit)
{
	char buffer[128] = {0};
	if(name)
	{
		sprintf(buffer, "%s.%s", config, name);
		return uci_set_unit(buffer, section, commit);
	}
	else
	    return uci_add_unit(config, section, commit);
}

int get_option_value(const char *pConfig, const char *pSection, const char *pOption, char *pValue, unsigned int nSize)
{
	int ret = -1;
	char buffer[128] = {0};	

	if (!pConfig || !pSection || !pValue)
	{
        LOG(DLOG_ERR, "wrong para!");
        goto out;
	}
    if(!pOption)
		sprintf(buffer, "%s.%s", pConfig, pSection);
	else
		sprintf(buffer, "%s.%s.%s", pConfig, pSection, pOption);
	
	if(0 != (ret = uci_get_value(buffer, pValue)))
		memset(pValue, 0, sizeof(nSize));
	ret = 0;
out:
	return ret;
}

int set_option_value(const char *pConfig, const char *pSection, const char *pOption, char *pValue)
{
	int ret = -1;	
	char buffer[128] = {0};	
	
	if (!pConfig || !pSection || !pValue)
	{
		LOG(DLOG_ERR, "wrong para!");
		goto out;
	}
    if(!pOption)
		sprintf(buffer, "%s.%s", pConfig, pSection);
	else
		sprintf(buffer, "%s.%s.%s", pConfig, pSection, pOption);
	ret = uci_set_unit(buffer, pValue, false);
	ret = uci_commit_config((char *)pConfig);
out:
	return ret;
}

int set_option_value_no_commit(const char *pConfig, const char *pSection, const char *pOption, char *pValue)
{
	int ret = -1;	
	char buffer[128] = {0};	
	
	if (!pConfig || !pSection || !pValue)
	{
		LOG(DLOG_ERR, "wrong para!");
		goto out;
	}
	if(!pOption)
		sprintf(buffer, "%s.%s", pConfig, pSection);
	else
		sprintf(buffer, "%s.%s.%s", pConfig, pSection, pOption);;
	ret = uci_set_unit(buffer, pValue, false);
out:
	return ret;
}

