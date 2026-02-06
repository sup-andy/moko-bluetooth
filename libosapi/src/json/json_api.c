#ifdef __cplusplus
#if __cplusplus
    extern "C"{
#endif
#endif /* End of #ifdef __cplusplus */
#include "json_api.h"

static void *Get_Int_Vargs(JSON *jso, va_list args);
static void *Get_Int64_Vargs(JSON *jso, va_list args);
static void *Get_Dbl_Vargs(JSON *jso, va_list args);
static void *Get_Str_Vargs(JSON *jso, va_list args);
static void *Get_IMS_Vargs(JSON *jso, va_list args);
static void *Get_SMI_Vargs(JSON *jso, va_list args);
static void *Get_Ary_Vargs(JSON *jso, va_list args);
static void *Get_LInt_Vargs(JSON *jso, va_list args);
static void *Get_LStr_Vargs(JSON *jso, va_list args);
static void *Get_LSMI_Vargs(JSON *jso, va_list args);
static void *Get_LObj_Vargs(JSON *jso, va_list args);
static void *Get_Obj_Vargs(JSON *jso, va_list args);

static void *Set_Int_Vargs(JSON *jso, va_list args);
static void *Set_Int64_Vargs(JSON *jso, va_list args);
static void *Set_Dbl_Vargs(JSON *jso, va_list args);
static void *Set_Str_Vargs(JSON *jso, va_list args);
static void *Set_IMS_Vargs(JSON *jso, va_list args);
static void *Set_SMI_Vargs(JSON *jso, va_list args);
static void *Set_Ary_Vargs(JSON *jso, va_list args);
static void *Set_LInt_Vargs(JSON *jso, va_list args);
static void *Set_LStr_Vargs(JSON *jso, va_list args);
static void *Set_LIMS_Vargs(JSON *jso, va_list args);
static void *Set_LObj_Vargs(JSON *jso, va_list args);
static void *Set_Obj_Vargs(JSON *jso, va_list args);

static void *Set_Int_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_Int64_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_Dbl_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_Str_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_IMS_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_SMI_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_Ary_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_LInt_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_LStr_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_LIMS_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_LObj_Vargs_With_Check(JSON *jso, va_list args);
static void *Set_Obj_Vargs_With_Check(JSON *jso, va_list args);



 JSON *Json_Parse(const char *str)
{
	return json_tokener_parse(str);
}

 JSON_T Json_Get_Type(JSON *jso)
{
	return json_object_get_type(jso);
}

 void Json_Free(JSON *jso)
{
	if(jso)
	{
		json_object_put(jso);
		jso = NULL;
	}
}

 JSON *Json_Get_Object(JSON *jso, const char *key)
{
	JSON *subjso = NULL;
	if(!json_object_object_get_ex(jso, key, &subjso))
		subjso = NULL;
	return subjso;
}

 int Json_Get_Array_Length(JSON *jso)
{
	return json_object_array_length(jso);
}

 JSON *Json_Get_Array_Index(JSON *jso, int idx)
{
	return json_object_array_get_idx(jso, idx);
}

static int Json_Get_Inline_Int(JSON *jso)
{
	return json_object_get_int(jso);
}

static int64_t Json_Get_Inline_Int64(JSON *jso)
{
	return json_object_get_int64(jso);
}

static double Json_Get_Inline_Dbl(JSON *jso)
{
	return json_object_get_double(jso);
}

static const char *Json_Get_Inline_String(JSON *jso)
{
	return json_object_get_string(jso);
}

JSON *Json_New_Int(int i)
{
	return json_object_new_int(i);
}

JSON *Json_New_Int64(int64_t i)
{
	return json_object_new_int64(i);
}

 JSON *Json_New_Dbl(double i)
{
	return json_object_new_double(i);
}

 JSON *Json_New_Str(const char *s)
{
	return json_object_new_string(s);
}

char *Json_Get_String(JSON *jso, const char *name)
{
	JSON *subjso = NULL;
	if(!name || !jso) return NULL;
	if((subjso = Json_Get_Object(jso, name)) && (JSON_T_STRING == Json_Get_Type(subjso)))
		return (char *)Json_Get_Inline_String(subjso);
	return NULL;
}

int Json_Get_Int(JSON *jso, const char *name, int *value)
{
	JSON *subjso = NULL;
	if(!name || !jso) return -1;
	if((subjso = Json_Get_Object(jso, name)) && (JSON_T_INT == Json_Get_Type(subjso)))
	{
		*value = (int)Json_Get_Inline_Int(subjso);
		return 0;
	}
	return -1;
}

int Json_Get_Int64(JSON *jso, const char *name, int64_t *value)
{
	JSON *subjso = NULL;
	if(!name || !jso) return -1;
	if((subjso = Json_Get_Object(jso, name)) && (JSON_T_INT == Json_Get_Type(subjso)))
	{
		*value = (int64_t)Json_Get_Inline_Int64(subjso);
		return 0;
	}
	return -1;
}

int Json_Get_Dbl(JSON *jso, const char *name, double *value)
{
	JSON *subjso = NULL;
	if(!name || !jso) return -1;
	if((subjso = Json_Get_Object(jso, name)) && (JSON_T_DOUBLE == Json_Get_Type(subjso)))
	{
		*value = (double)Json_Get_Inline_Dbl(subjso);
		return 0;
	}
	return -1;
}

JSON *Json_New_Object(void)
{
	JSON *jso;
	jso = json_object_new_object();
	if (jso == NULL ||Json_Get_Type(jso) != JSON_T_OBJECT)
        return NULL;
	return jso;
}

JSON *Json_New_Array(void)
{
	JSON *jso;
	jso = json_object_new_array();
	if (jso == NULL ||Json_Get_Type(jso) != JSON_T_ARRAY)
        return NULL;
	return jso;
}
int Json_Add_Obj_Obj(JSON *obj, const char *name, JSON *new_obj)
{

    if (!name || !obj)
        return -1;

	new_obj = (new_obj ? new_obj : Json_New_Object());
	if (new_obj == NULL) 
		return -1;
	
    json_object_object_add(obj, name, new_obj);
    return 0;
}

int Json_Add_Obj_Str(JSON *obj, const char *name, const char *value)
{
    JSON *new_obj=NULL;

    if (!name || !obj)
        return -1;

    new_obj = Json_New_Str(value ? value : "");
    
    if (!new_obj ||
        Json_Get_Type(new_obj) != JSON_T_STRING)
        return -1;

    json_object_object_add(obj, name, new_obj);
    return 0;
}

int Json_Add_Obj_Int(JSON *obj, const char *name, const int value)
{
    JSON *new_obj=NULL;

    if (!name || !obj)
        return -1;

    new_obj = Json_New_Int(value);
    
    if (!new_obj ||
        Json_Get_Type(new_obj) != JSON_T_INT)
        return -1;

    json_object_object_add(obj, name, new_obj);
    return 0;
}

int Json_Add_Obj_Int64(JSON *obj, const char *name, const int64_t value)
{
    JSON *new_obj=NULL;

    if (!name || !obj)
        return -1;

    new_obj = Json_New_Int64(value);
    
    if (!new_obj ||
        Json_Get_Type(new_obj) != JSON_T_INT)
        return -1;

    json_object_object_add(obj, name, new_obj);
    return 0;
}

int Json_Add_Obj_Dbl(JSON *obj, const char *name, const double value)
{
    JSON *new_obj=NULL;

    if (!name || !obj)
        return -1;

    new_obj = Json_New_Dbl(value);
    
    if (!new_obj ||
        Json_Get_Type(new_obj) != JSON_T_DOUBLE)
        return -1;

    json_object_object_add(obj, name, new_obj);
    return 0;
}

int Json_Add_Obj_Arr(JSON *obj,JSON *new_obj)
{
    if ( !obj || !new_obj)
        return -1;
	
    return json_object_array_add(obj, new_obj);
}

char *Json_Obj_To_String(JSON *obj, int *len)
{
    const char *p = NULL;
	char *string = NULL;

    if (!obj)
        return NULL;

    p = json_object_to_json_string(obj);
    if(!p) return NULL;
	if(len) *len = strlen(p);
	string = strdup(p);
	
    return string;   
}

static void *Get_Int_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int *value = NULL;
	
    key = va_arg(args, char *);
    Nil_Gono(key, ret, NULL, Err_Return);
    value = va_arg(args, int *);
    Nil_Gono(value, ret, NULL, Err_Return);

    Json_Get_Int(jso, key, value);
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_Int_Vargs!");
	return ret;
}

static void *Get_Int64_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int64_t *value = NULL;
	
    key = va_arg(args, char *);
    Nil_Gono(key, ret, NULL, Err_Return);
    value = va_arg(args, int64_t *);
    Nil_Gono(value, ret, NULL, Err_Return);

    Json_Get_Int64(jso, key, value);
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_Int_Vargs!");
	return ret;
}

static void *Get_Dbl_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	double *value = NULL;
	
    key = va_arg(args, char *);
    Nil_Gono(key, ret, NULL, Err_Return);
    value = va_arg(args, double *);
    Nil_Gono(value, ret, NULL, Err_Return);

    Json_Get_Dbl(jso, key, value);
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_Int_Vargs!");
	return ret;
}

static void *Get_Str_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	char *str = NULL;
	char *ptr = NULL;
    key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);
    str = va_arg(args, char *);
	Nil_Gono(str, ret, NULL, Err_Return);

	if( NULL != (ptr = Json_Get_String(jso, key)))
        strcpy(str, ptr);
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_Str_Vargs!");
	return ret;
}

static void *Get_IMS_Vargs(JSON *jso, va_list args)
{
	int value = 0;	
	void *ret = NULL;
	char *key = NULL;
	char *str = NULL;
	
    key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);
    str = va_arg(args, char *);
	Nil_Gono(str, ret, NULL, Err_Return);

    if(!Json_Get_Int(jso, key, &value))
		sprintf(str, "%d", value);
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_IMS_Vargs!");
	return ret;
}

static void *Get_SMI_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	char *ptr = NULL;
	int *value = NULL;
	
    key = va_arg(args, char *);
    Nil_Gono(key, ret, NULL, Err_Return);
    value = va_arg(args, int *);
    Nil_Gono(value, ret, NULL, Err_Return);

	if( NULL != (ptr = Json_Get_String(jso, key)))
    	if(safe_strtol(ptr, 0, (long *)value))
			Err_Goto(ret, NULL, Err_Return);
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_SMI_Vargs!");
	return ret;
}

static void *Get_Ary_Vargs(JSON *jso, va_list args)
{
	int i, type, num, max, arylen = 0;
	void *ret = NULL;
	char *key = NULL;
	int *it;
	double *db;	
	int64_t *it64;	
	char *chr;
	const char *value = NULL;
	JSON *jsonp = NULL;

	Nil_Gono((key = va_arg(args, char *)), ret, NULL, Err_Return);
    jsonp = Json_Get_Object(jso, key);
    if(jsonp != JSON_T_NULL)
    {
	    Nil_Gono((JSON_T_ARRAY == Json_Get_Type(jsonp)), ret, NULL, Err_Return);
        arylen = Json_Get_Array_Length(jsonp);
    }
	num = va_arg(args, int);
	max = num > arylen ? arylen : num;
	for(i = 0; i < max; i++)
	{
	    JSON *jsonv = NULL;
		JSON_T typev = JSON_T_NULL;
	    type = va_arg(args, int);
		jsonv = Json_Get_Array_Index(jsonp, i);
		typev = Json_Get_Type(jsonv);	
		switch (type)
    	{
			case V_INT:
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_INT)
					Err_Goto(ret, NULL, Err_Return);
				va_arg(args, void *);
				it = va_arg(args, void *);
    			*it = Json_Get_Inline_Int(jsonv);
				break;
			case V_INT64:
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_INT)
					Err_Goto(ret, NULL, Err_Return);
				va_arg(args, void *);
    			it64 = va_arg(args, void *);
    			*it64 = Json_Get_Inline_Int64(jsonv);
				break;
			case V_DBL:
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_INT)
					Err_Goto(ret, NULL, Err_Return);
				va_arg(args, void *);
				db = va_arg(args, void *);
    			*db = Json_Get_Inline_Dbl(jsonv);
				break;	
		    case V_STR:	
				if(typev == JSON_T_NULL)
					continue;	
				if(typev != JSON_T_STRING) 
					Err_Goto(ret, NULL, Err_Return);
				va_arg(args, void *);
				chr = va_arg(args, void *);
    			if(NULL != (value = Json_Get_Inline_String(jsonv)))
    			    strcpy(chr, value);
				break;
			case V_IMS:
				LOG(DLOG_ERR, "Not support type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
                break;
			case V_SMI:
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_STRING)
					Err_Goto(ret, NULL, Err_Return);
				va_arg(args, void *);
				it = va_arg(args, void *);
				if(NULL != (value = Json_Get_Inline_String(jsonv)))
					if(safe_strtol(value, 0, (long *)it))
						Err_Goto(ret, NULL, Err_Return);
                break;		
			case V_OBJ:
				if(typev == JSON_T_NULL)
					typev = JSON_T_OBJECT;	
				if(typev != JSON_T_OBJECT) 
					Err_Goto(ret, NULL, Err_Return);
				Nil_Goto((args = ret = Get_Obj_Vargs(jsonv,args)), Err_Return);
				break;
			default:
				LOG(DLOG_ERR, "unkown or unsupport type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;		
		}
	}
	if(num > arylen) 
	{
		max = num - arylen;
		for(i = 0; i < max; i++)
	    {
			type = va_arg(args, int);
			switch (type)
        	{
    			case V_INT:
    			case V_INT64:
    		    case V_STR:
    		    case V_DBL:
    			case V_SMI:
    				va_arg(args, void *);
    				va_arg(args, void *);
                    break;		
    			case V_OBJ:
    				Nil_Goto((args = ret = Get_Obj_Vargs(NULL,args)), Err_Return);
    				break;
				case V_IMS:
    				LOG(DLOG_ERR, "Not support type %d, pkey=%s", type, key);
    				Err_Goto(ret , NULL, Err_Return);
                    break;	
    			default:
    				LOG(DLOG_ERR, "unkown or unsupport type %d, pkey=%s", type, key);
    				Err_Goto(ret , NULL, Err_Return);
    				break;		
    		}
		}
	}
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_Ary_Vargs!");
	return ret;
}

static void *Get_LInt_Vargs(JSON *jso, va_list args)
{
	int i, num, arylen = 0;
	void *ret = NULL;
	char *key = NULL;
	int *intary = NULL;
	JSON *jsonp = NULL;

	Nil_Gono(jso, ret, NULL, Err_Return);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);
	num = va_arg(args, int);
	intary = va_arg(args, int *);
	Nil_Gono(intary, ret, NULL, Err_Return);
	
	jsonp = Json_Get_Object(jso, key);
    if(JSON_T_NULL != jsonp)
    {
	    Nil_Gono((JSON_T_ARRAY == Json_Get_Type(jsonp)), ret, NULL, Err_Return);
        arylen = Json_Get_Array_Length(jsonp);
    }
	num = num > arylen ? arylen : num;
	for(i = 0; i < num; i++)
	{
		JSON *jsonv = Json_Get_Array_Index(jsonp, i);
		intary[i] = Json_Get_Inline_Int(jsonv);
	}
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_LInt_Vargs!");
	return ret;
}

static void *Get_LStr_Vargs(JSON *jso, va_list args)
{
	int i, arylen = 0;
	void *ret = NULL;
	char *key = NULL;
	char *tok = NULL;
	char *value = NULL;
	JSON *jsonp = NULL;

	Nil_Gono(jso, ret, NULL, Err_Return);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);
	value = va_arg(args, char *);
	Nil_Gono(value, ret, NULL, Err_Return);
	tok = va_arg(args, char *);
	Nil_Gono(tok, ret, NULL, Err_Return);
	
	jsonp = Json_Get_Object(jso, key);
    if(JSON_T_NULL != jsonp)
    {
	    Nil_Gono((JSON_T_ARRAY == Json_Get_Type(jsonp)), ret, NULL, Err_Return);
        arylen = Json_Get_Array_Length(jsonp);
    }
	for(i = 0; i < arylen; i++)
	{
		JSON *jsonv = Json_Get_Array_Index(jsonp, i);
		if(i) strcat(value, tok);
		strcat(value, Json_Get_Inline_String(jsonv));
	}
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_LStr_Vargs!");
	return ret;
}

static void *Get_LSMI_Vargs(JSON *jso, va_list args)
{
	int i, num, arylen = 0;
	void *ret = NULL;
	char *key = NULL;
	int *intary = NULL;
	JSON *jsonp = NULL;
	const char *value = NULL;

	Nil_Gono(jso, ret, NULL, Err_Return);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);
	num = va_arg(args, int);
	intary = va_arg(args, int *);
	Nil_Gono(intary, ret, NULL, Err_Return);
	
	jsonp = Json_Get_Object(jso, key);
    if(JSON_T_NULL != jsonp)
    {
	    Nil_Gono((JSON_T_ARRAY == Json_Get_Type(jsonp)), ret, NULL, Err_Return);
        arylen = Json_Get_Array_Length(jsonp);
    }
	num = num > arylen ? arylen : num;
	for(i = 0; i < num; i++)
	{
		JSON *jsonv = Json_Get_Array_Index(jsonp, i);
	    value = Json_Get_Inline_String(jsonv);
		Nil_Gono(value, ret, NULL, Err_Return);
		if(safe_strtol(value, 0, (long *)&intary[i]))
			Err_Goto(ret, NULL, Err_Return);
	}
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_LSMI_Vargs!");
	return ret;
}

static void *Get_LAry_Vargs(JSON *jso, va_list args)
{
	int i, type, num, size = 0, arylen = 0;
	void *ret = NULL;
	char *key = NULL;
	void *ary = NULL;
	int *intary;
	double *dblary;
	int64_t *intary64;	
	char *charary;
	const char *value = NULL;
	JSON *jsonp = NULL;

	Nil_Gono((key = va_arg(args, char *)), ret, NULL, Err_Return);
    jsonp = Json_Get_Object(jso, key);
	num = va_arg(args, int);
    type = va_arg(args, int);
    if(jsonp != JSON_T_NULL)
    {
	    Nil_Gono((JSON_T_ARRAY == Json_Get_Type(jsonp)), ret, NULL, Err_Return);
        arylen = Json_Get_Array_Length(jsonp);
    }
	for(i = 0; i < num; i++)
	{
		JSON *jsonv = NULL;
		JSON_T typev = JSON_T_NULL;
		if(i < arylen)
		{
			jsonv = Json_Get_Array_Index(jsonp, i);
		    typev = Json_Get_Type(jsonv);
		}
		switch(type)
		{
			case V_INT:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((ary = va_arg(args, void *)), ret, NULL, Err_Return);
				}
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_INT)
					Err_Goto(ret, NULL, Err_Return);
    			intary = (int *)ary;
    			intary[i] = Json_Get_Inline_Int(jsonv);
				break;
			case V_INT64:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((ary = va_arg(args, void *)), ret, NULL, Err_Return);
				}
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_INT)
					Err_Goto(ret, NULL, Err_Return);
    			intary64 = (int64_t *)ary;
    			intary64[i] = Json_Get_Inline_Int64(jsonv);
				break;
			case V_DBL:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((ary = va_arg(args, void *)), ret, NULL, Err_Return);
				}
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_DOUBLE)
					Err_Goto(ret, NULL, Err_Return);
    			dblary = (double *)ary;
    			dblary[i] = Json_Get_Inline_Dbl(jsonv);
				break;
			case V_STR:
				if(i == 0)	
				{
					size = va_arg(args, int);
					Nil_Gono((ary = va_arg(args, void *)), ret, NULL, Err_Return);
				}	
				if(typev == JSON_T_NULL)
					continue;	
				if(typev != JSON_T_STRING) 
					Err_Goto(ret, NULL, Err_Return);
				charary = (char *)(ary) + i*size;
    			if(NULL != (value = Json_Get_Inline_String(jsonv)) && (size > strlen(value)))
    			    strcpy(charary, value);
				break;
			case V_IMS:
				LOG(DLOG_ERR, "Not support type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
                break;
			case V_SMI:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((ary = va_arg(args, void *)), ret, NULL, Err_Return);
				}
				if(typev == JSON_T_NULL)
					continue;
				if(typev != JSON_T_STRING)
					Err_Goto(ret, NULL, Err_Return);
				intary = (int *)ary;
				if(NULL != (value = Json_Get_Inline_String(jsonv)))
					if(safe_strtol(value, 0, (long *)&intary[i]))
						Err_Goto(ret, NULL, Err_Return);
                break;		
			case V_OBJ:
				if(typev == JSON_T_NULL)
					typev = JSON_T_OBJECT;	
				if(typev != JSON_T_OBJECT) 
					Err_Goto(ret, NULL, Err_Return);
				if(i) type = va_arg(args, int);
				Nil_Goto((args = ret = Get_Obj_Vargs(jsonv,args)), Err_Return);
				break;
			default:
				LOG(DLOG_ERR, "unkown or unsupport type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;		
		}
	}
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_LAry_Vargs!");
	return ret;
}

static void *Get_LObj_Vargs(JSON *jso, va_list args)
{
	
	int i, num, arylen = 0;
	void *ret = NULL;
	char *key = NULL;
    JSON *jsonp = NULL;
	JSON **jsonary = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	Nil_Gono((key = va_arg(args, char *)), ret, NULL, Err_Return);
	num = va_arg(args, int);
	jsonary = va_arg(args, void *);
	if(num) Nil_Gono(jsonary, ret, NULL, Err_Return);	

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	jsonp = Json_Get_Object(jso, key);
    if(jsonp != JSON_T_NULL)
    {
	    Nil_Gono((JSON_T_ARRAY == Json_Get_Type(jsonp)), ret, NULL, Err_Return);
        arylen = Json_Get_Array_Length(jsonp);
	
    }
	arylen = (arylen > num ? num : arylen);
	for(i = 0; i < arylen; i++)
		jsonary[i] = Json_Get_Array_Index(jsonp, i);
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_LObj_Vargs!");
	return ret;
}


static void *Get_Obj_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	int i, type, num;
	char *key = NULL;
    JSON *jsonp = NULL;
	
	key = va_arg(args, char *);
	if (key == NULL)
		jsonp = jso;
	else
        jsonp = Json_Get_Object(jso, key);
    num = va_arg(args, int);
	
	for(i = 0; i < num; i++)
	{
	    type = va_arg(args, int);
		switch (type)
    	{
    	    case V_INT:
				Nil_Goto((args = ret = Get_Int_Vargs(jsonp,args)), Err_Return);
                break;
			case V_INT64:
				Nil_Goto((args = ret = Get_Int64_Vargs(jsonp,args)), Err_Return);
                break;
    	    case V_DBL:
				Nil_Goto((args = ret = Get_Dbl_Vargs(jsonp,args)), Err_Return);
                break;	
			case V_STR:
				Nil_Goto((args = ret = Get_Str_Vargs(jsonp,args)), Err_Return);
                break;
			case V_IMS:
				Nil_Goto((args = ret = Get_IMS_Vargs(jsonp,args)), Err_Return);
                break;
			case V_SMI:
				Nil_Goto((args = ret = Get_SMI_Vargs(jsonp,args)), Err_Return);
                break;	
			case V_ARY:
				Nil_Goto((args = ret = Get_Ary_Vargs(jsonp,args)), Err_Return);
                break;
			case V_OBJ:
				Nil_Goto((args = ret = Get_Obj_Vargs(jsonp,args)), Err_Return);
                break;
			case V_LINT:
				Nil_Goto((args = ret = Get_LInt_Vargs(jsonp,args)), Err_Return);
                break;
			case V_LSTR:
				Nil_Goto((args = ret = Get_LStr_Vargs(jsonp,args)), Err_Return);
                break;
			case V_LIMS:
				LOG(DLOG_ERR, "Not Support type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
                break;
			case V_LSMI:
				Nil_Goto((args = ret = Get_LSMI_Vargs(jsonp,args)), Err_Return);
                break;
			case V_LARY:
				Nil_Goto((args = ret = Get_LAry_Vargs(jsonp,args)), Err_Return);
                break;				
			case V_LOBJ:
				Nil_Goto((args = ret = Get_LObj_Vargs(jsonp,args)), Err_Return);
				break;		
			default:
				LOG(DLOG_ERR, "unkown type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
        }
	}
	
    ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Get_Obj_Vargs!");
	return ret;
}

int _Get_Obj_Vargs(JSON *jso, int num, va_list args)
{	
	int ret = -1;
    int i, type;
	JSON *jsonp = jso;

	Nil_Gono(jsonp, ret, -1, Err_Return);
	for(i = 0; i < num; i++)
	{
	    type = va_arg(args, int);
		switch (type)
    	{
    	    case V_INT:
				Nil_Goto((args = Get_Int_Vargs(jsonp,args)), Err_Return);
                break;
		    case V_INT64:
				Nil_Goto((args = Get_Int64_Vargs(jsonp,args)), Err_Return);
                break;
    	    case V_DBL:
				Nil_Goto((args = Get_Dbl_Vargs(jsonp,args)), Err_Return);
                break;
			case V_STR:
				Nil_Goto((args = Get_Str_Vargs(jsonp,args)), Err_Return);
                break;
			case V_IMS:
				Nil_Goto((args = Get_IMS_Vargs(jsonp,args)), Err_Return);
                break;
			case V_SMI:
				Nil_Goto((args = Get_SMI_Vargs(jsonp,args)), Err_Return);
                break;	
			case V_ARY:
				Nil_Goto((args = Get_Ary_Vargs(jsonp,args)), Err_Return);
                break;
			case V_OBJ:
				Nil_Goto((args = Get_Obj_Vargs(jsonp,args)), Err_Return);
                break;
			case V_LINT:
				Nil_Goto((args = Get_LInt_Vargs(jsonp,args)), Err_Return);
                break;
			case V_LSTR:
				Nil_Goto((args = Get_LStr_Vargs(jsonp,args)), Err_Return);
                break;
			case V_LIMS:
				LOG(DLOG_ERR, "Not Support type %d", type);
				Err_Goto(ret , -1, Err_Return);
                break;
			case V_LSMI:
				Nil_Goto((args = Get_LSMI_Vargs(jsonp,args)), Err_Return);
                break;	
			case V_LARY:
				Nil_Goto((args = Get_LAry_Vargs(jsonp,args)), Err_Return);
                break;				
			case V_LOBJ:
				Nil_Goto((args = Get_LObj_Vargs(jsonp,args)), Err_Return);
				break;	
			default:
				LOG(DLOG_ERR, "unkown type %d", type);
				Err_Goto(ret , -1, Err_Return);
				break;
        }
	}
	ret = 0;
	return ret;
	
Err_Return:
	LOG(DLOG_ERR, "Error: _Get_Obj_Vargs!");
	return ret;
}

/*
 *  {"nx":[1,2],"value":[{"ssid":"xx","eyp":"xx"},{"ssid":"xx","eyp":"xx"}],"channel":1}
 *	ret = Prase_Json(gJson, 3,
 *                                     V_ARY, "nx",     2,
 *	                                   V_INT, NULL,     &wifi.nx1,
 *	                                   V_INT, NULL,     &wifi.nx2,
 *                                     V_ARY, "value",  2,
 *                                     V_OBJ, NULL,     2,
 *                                     V_STR, "ssid",   wifi0_ssid0.ssid,  
 *                                     V_STR, "eyp",    wifi0_ssid0.eyp, 
 *                                     V_OBJ, NULL,     2,
 *                                     V_STR, "ssid",   wifi0_ssid1.ssid,  
 *                                     V_STR, "eyp",    wifi0_ssid1.eyp, 
 *	                                   V_INT, "channel",&wifi.channel,
 */
int Prase_Json_String(char *body, int num, ...)
{
    int ret = -1;
    va_list args;
	JSON *data = NULL;
	Nil_Gono(body, ret, -1, Err_Return);
	data = Json_Parse(body);
	Nil_Gono(data, ret, -1, Err_Return);
    va_start(args, num);
	ret =  _Get_Obj_Vargs(data, num, args);
    va_end(args);
	
Err_Return:
	Json_Free(data);
    return ret;
}

int Prase_Json(JSON *data, int num, ...)
{
    int ret = -1;
    va_list args;
	Nil_Gono(data, ret, -1, Err_Return);
    va_start(args, num);
	ret =  _Get_Obj_Vargs(data, num, args);
    va_end(args);
	
Err_Return:
    return ret;
}

static void *Set_Int_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int value = 0;
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	key = va_arg(args, char *);
	value = va_arg(args, int);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Int(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Int(value));
		
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Set_Int_Vargs key(%s) value(%d)!", key, value);
	return ret;
}

static void *Set_Int_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int check = 0;
	int value = 0;
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	value = va_arg(args, int);
	if(!check)
		Err_Goto(ret, args, Err_Return);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Int(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Int(value));
			
	ret = args;
	return ret;
	
Err_Return:	
	if(check) LOG(DLOG_ERR, "Error: Set_Int_Vargs key(%s) value(%d)!", key, value);
	return ret;
}


static void *Set_Int64_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int64_t value = 0;
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	key = va_arg(args, char *);
	value = va_arg(args, int64_t);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Int64(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Int64(value));
		
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Set_Int64_Vargs key(%s) value(%lu)!", key, value);
	return ret;
}

static void *Set_Int64_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int check = 0;
	int64_t value = 0;
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	value = va_arg(args, int64_t);
	if(!check)
		Err_Goto(ret, args, Err_Return);	
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Int64(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Int64(value));
		
	ret = args;
	return ret;
	
Err_Return:	
	if(check) LOG(DLOG_ERR, "Error: Set_Int64_Vargs key(%s) value(%lu)!", key, value);
	return ret;
}


static void *Set_Dbl_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	double value = 0;
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	key = va_arg(args, char *);
	value = va_arg(args, double);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Dbl(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Dbl(value));
		
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Set_Dbl_Vargs key(%s) value(%f)!", key, value);
	return ret;
}

static void *Set_Dbl_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int check = 0;
	double value = 0;
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	value = va_arg(args, double);
	if(!check)
		Err_Goto(ret, args, Err_Return);		
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Dbl(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Dbl(value));
		
	ret = args;
	return ret;
	
Err_Return:	
	if(check) LOG(DLOG_ERR, "Error: Set_Dbl_Vargs key(%s) value(%f)!", key, value);
	return ret;
}


static void *Set_Str_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	char *str = NULL;
	JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
    key = va_arg(args, char *);
    str = va_arg(args, char *);
	Nil_Gono(str, ret, NULL, Err_Return);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

	if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Str(jso, key, str);
	else
		Json_Add_Obj_Arr(jso, Json_New_Str(str));
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Set_Str_Vargs key(%s) str(%s)!", key, str);
	return ret;
}

static void *Set_Str_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	char *str = NULL;
	int check = 0;
	JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
    key = va_arg(args, char *);
    str = va_arg(args, char *);
	if(!check)
		Err_Goto(ret, args, Err_Return);	
	Nil_Gono(str, ret, NULL, Err_Return);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

	if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Str(jso, key, str);
	else
		Json_Add_Obj_Arr(jso, Json_New_Str(str));

	ret = args;
	return ret;
	
Err_Return:	
	if(check) LOG(DLOG_ERR, "Error: Set_Str_Vargs key(%s) str(%s)!", key, str);
	return ret;
}


static void *Set_IMS_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int value;
	char str[64] = {0};
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	key = va_arg(args, char *);
	value = va_arg(args, int);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);
	
    sprintf(str, "%d", value);
    if(JSON_T_OBJECT == jtype)
		Json_Add_Obj_Str(jso, key, str);
	else
		Json_Add_Obj_Arr(jso, Json_New_Str(str));
		
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Set_IMS_Vargs!");
	return ret;
}

static void *Set_IMS_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	int check = 0;
	int value;
	char str[64] = {0};
    JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	value = va_arg(args, int);
	if(!check)
		Err_Goto(ret, args, Err_Return);	
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);
	
    sprintf(str, "%d", value);
    if(JSON_T_OBJECT == jtype)
		Json_Add_Obj_Str(jso, key, str);
	else
		Json_Add_Obj_Arr(jso, Json_New_Str(str));
	
	ret = args;
	return ret;
	
Err_Return:	
	if(check) LOG(DLOG_ERR, "Error: Set_IMS_Vargs!");
	return ret;
}


static void *Set_SMI_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	char *str = NULL;
	int value = 0;
	JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
    key = va_arg(args, char *);
    str = va_arg(args, char *);
	Nil_Gono(str, ret, NULL, Err_Return);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

	safe_strtol(str, 0, (long *)&value);	
    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Int(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Int(value));
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Set_SMI_Vargs!");
	return ret;
}

static void *Set_SMI_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	char *str = NULL;
	int check = 0;
	int value = 0;
	JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
    key = va_arg(args, char *);
    str = va_arg(args, char *);
	if(!check)
		Err_Goto(ret, args, Err_Return);	
	Nil_Gono(str, ret, NULL, Err_Return);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);

	safe_strtol(str, 0, (long *)&value);	
    if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Int(jso, key, value);
	else
		Json_Add_Obj_Arr(jso, Json_New_Int(value));
	
	ret = args;
	return ret;
	
Err_Return:	
	if(check) LOG(DLOG_ERR, "Error: Set_SMI_Vargs!");
	return ret;
}


static void *Set_Ary_Vargs(JSON *jso, va_list args)
{
	int i, type, num;
	void *ret = NULL;
	char *key = NULL;
	JSON *jsonp = NULL;

    Nil_Gono(jso, ret, NULL, Err_Return);
	Nil_Gono((key = va_arg(args, char *)), ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);

    num = va_arg(args, int);
	for(i = 0; i < num; i++)
	{
	    type = va_arg(args, int);
		switch (type)
    	{
    	    case V_INT:
				Nil_Goto((args = ret = Set_Int_Vargs(jsonp,args)), Err_Return);
                break;
			case V_INT64:
				Nil_Goto((args = ret = Set_Int64_Vargs(jsonp,args)), Err_Return);				
				break;
    	    case V_DBL:
				Nil_Goto((args = ret = Set_Dbl_Vargs(jsonp,args)), Err_Return);
                break;
			case V_STR:
				Nil_Goto((args = ret = Set_Str_Vargs(jsonp,args)), Err_Return);
                break;
			case V_IMS:
				Nil_Goto((args = ret = Set_IMS_Vargs(jsonp,args)), Err_Return);
                break;
			case V_SMI:
				Nil_Goto((args = ret = Set_SMI_Vargs(jsonp,args)), Err_Return);
                break;	
			case V_OBJ:
				Nil_Goto((args = ret = Set_Obj_Vargs(jsonp,args)), Err_Return);
                break;
			default:
				LOG(DLOG_ERR, "unkown or unsupport type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
        }
	}
    Json_Add_Obj_Obj(jso, key, jsonp);
	
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: Set_Ary_Vargs!");
	return ret;
}

static void *Set_Ary_Vargs_With_Check(JSON *jso, va_list args)
{
	int i, type, num;
	int check = 0;
	void *ret = NULL;
	char *key = NULL;
	JSON *jsonp = NULL;

    Nil_Gono(jso, ret, NULL, Err_Return);
	check = va_arg(args, int);
	Nil_Gono((key = va_arg(args, char *)), ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);

    num = va_arg(args, int);
	for(i = 0; i < num; i++)
	{
	    type = va_arg(args, int);
		switch (type)
    	{
    	    case V_INT:
				Nil_Goto((args = ret = Set_Int_Vargs_With_Check(jsonp,args)), Err_Return);
                break;
			case V_INT64:
				Nil_Goto((args = ret = Set_Int64_Vargs_With_Check(jsonp,args)), Err_Return);				
				break;
    	    case V_DBL:
				Nil_Goto((args = ret = Set_Dbl_Vargs_With_Check(jsonp,args)), Err_Return);
                break;
			case V_STR:
				Nil_Goto((args = ret = Set_Str_Vargs_With_Check(jsonp,args)), Err_Return);
                break;
			case V_IMS:
				Nil_Goto((args = ret = Set_IMS_Vargs_With_Check(jsonp,args)), Err_Return);
                break;
			case V_SMI:
				Nil_Goto((args = ret = Set_SMI_Vargs_With_Check(jsonp,args)), Err_Return);
                break;	
			case V_OBJ:
				Nil_Goto((args = ret = Set_Obj_Vargs_With_Check(jsonp,args)), Err_Return);
                break;
			default:
				LOG(DLOG_ERR, "unkown or unsupport type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
        }
	}
	if(!check)	
		Err_Goto(ret, args, Err_Return);	
	
    Json_Add_Obj_Obj(jso, key, jsonp);

	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	if(check) LOG(DLOG_ERR, "Error: Set_Ary_Vargs!");
	return ret;
}


static void *Set_LInt_Vargs(JSON *jso, va_list args)
{
	int i = 0, num = 0;
	void *ret = NULL;
	char *key = NULL;
	int  *value;
    JSON *jsonp;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);	
	num = va_arg(args, int);
	value = va_arg(args, int *);
	Nil_Gono(value, ret, NULL, Err_Return);

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);
	for(i = 0; i < num; i++)
	    Json_Add_Obj_Arr(jsonp, Json_New_Int(value[i]));
	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: Set_LInt_Vargs!");
	return ret;
}

static void *Set_LInt_Vargs_With_Check(JSON *jso, va_list args)
{
	int i = 0, num = 0;
	void *ret = NULL;
	char *key = NULL;
	int check = 0;
	int  *value;
    JSON *jsonp = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);	
	num = va_arg(args, int);
	value = va_arg(args, int *);
	Nil_Gono(value, ret, NULL, Err_Return);

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);
	for(i = 0; i < num; i++)
	    Json_Add_Obj_Arr(jsonp, Json_New_Int(value[i]));
	
	if(!check)	
		Err_Goto(ret, args, Err_Return);	
	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	if(check) LOG(DLOG_ERR, "Error: Set_LInt_Vargs!");
	return ret;
}


static void *Set_LStr_Vargs(JSON *jso, va_list args)
{
	char *p, *q;
	void *ret = NULL;
	char *key = NULL;
	char *tok = NULL;
	char *value = NULL;
    JSON *jsonp = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);	
	value = va_arg(args, char *);
	Nil_Gono(value, ret, NULL, Err_Return);	
	tok = va_arg(args, char *);
	Nil_Gono(tok, ret, NULL, Err_Return);

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);
	q = strdup(value);
	p = strtok(q, tok);
	while(p)
	{
	    Json_Add_Obj_Arr(jsonp, Json_New_Str(p));
	    p = strtok(NULL, tok);
	}
	safe_free(q);
	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: Set_LStr_Vargs!");
	return ret;
}

static void *Set_LStr_Vargs_With_Check(JSON *jso, va_list args)
{
	char *p, *q;
	int check = 0;
	void *ret = NULL;
	char *key = NULL;
	char *tok = NULL;
	char *value = NULL;
    JSON *jsonp = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);	
	value = va_arg(args, char *);
	Nil_Gono(value, ret, NULL, Err_Return);	
	tok = va_arg(args, char *);
	Nil_Gono(tok, ret, NULL, Err_Return);

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);
	q = strdup(value);
	p = strtok(q, tok);
	while(p)
	{
	    Json_Add_Obj_Arr(jsonp, Json_New_Str(p));
	    p = strtok(NULL, tok);
	}
	safe_free(q);
	if(!check)	
		Err_Goto(ret, args, Err_Return);
	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	if(check) LOG(DLOG_ERR, "Error: Set_LStr_Vargs!");
	return ret;
}

static void *Set_LAry_Vargs(JSON *jso, va_list args)
{
	int i, type, num;
	void *ret = NULL;
	char *key = NULL;
	int *intary = NULL;
	double *dblary = NULL;
	int64_t *intary64 = NULL;	
	char **charary = NULL;
	char str[64] = {0};
	JSON *jsonp = NULL;
	JSON **jsonary = NULL;

    Nil_Gono(jso, ret, NULL, Err_Return);
	Nil_Gono((key = va_arg(args, char *)), ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);

    num = va_arg(args, int);
	type = va_arg(args, int);
	for(i = 0; i < num; i++)
	{
		switch (type)
    	{
    	    case V_INT:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((intary = va_arg(args, int *)), ret, NULL, Err_Return);
				}
				Json_Add_Obj_Arr(jsonp, Json_New_Int(intary[i]));
                break;
			case V_INT64:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((intary64 = va_arg(args, int64_t *)), ret, NULL, Err_Return);
				}
				Json_Add_Obj_Arr(jsonp, Json_New_Int64(intary64[i]));			
				break;	
    	    case V_DBL:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((dblary = va_arg(args, double *)), ret, NULL, Err_Return);
				}
				Json_Add_Obj_Arr(jsonp, Json_New_Dbl(dblary[i]));
                break;	
			case V_STR:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((charary = va_arg(args, void *)), ret, NULL, Err_Return);
				}	
				if(charary[i])
				    Json_Add_Obj_Arr(jsonp, Json_New_Str(charary[i]));
                break;
			case V_IMS:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((intary = va_arg(args, int *)), ret, NULL, Err_Return);
				}
				sprintf(str, "%d", intary[i]);
				Json_Add_Obj_Arr(jsonp, Json_New_Str(str));
                break;
			case V_SMI:
				LOG(DLOG_ERR, "Not Support type %d, key %s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;	
			case V_OBJ:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((jsonary = va_arg(args, void *)), ret, NULL, Err_Return);
				}
				if(jsonary[i])
				    Json_Add_Obj_Arr(jsonp, jsonary[i]);
                break;
			default:
				LOG(DLOG_ERR, "unkown or unsupport type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
        }
	}
    Json_Add_Obj_Obj(jso, key, jsonp);
	
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: Set_Ary_Vargs!");
	return ret;
}


static void *Set_LAry_Vargs_With_Check(JSON *jso, va_list args)
{
	int i, type, num;
	int check = 0;
	void *ret = NULL;
	char *key = NULL;
	int *intary = NULL;
	double *dblary = NULL;
	int64_t *intary64 = NULL;	
	char **charary = NULL;
	char str[64] = {0};
	JSON *jsonp = NULL;
	JSON **jsonary = NULL;

    Nil_Gono(jso, ret, NULL, Err_Return);
	check = va_arg(args, int);
	Nil_Gono((key = va_arg(args, char *)), ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);

    num = va_arg(args, int);
	type = va_arg(args, int);
	for(i = 0; i < num; i++)
	{
		switch (type)
    	{
    	    case V_INT:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((intary = va_arg(args, int *)), ret, NULL, Err_Return);
				}
				Json_Add_Obj_Arr(jsonp, Json_New_Int(intary[i]));
                break;
			case V_INT64:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((intary64 = va_arg(args, int64_t *)), ret, NULL, Err_Return);
				}
				Json_Add_Obj_Arr(jsonp, Json_New_Int64(intary64[i]));			
				break;	
    	    case V_DBL:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((dblary = va_arg(args, double *)), ret, NULL, Err_Return);
				}
				Json_Add_Obj_Arr(jsonp, Json_New_Dbl(dblary[i]));
                break;	
			case V_STR:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((charary = va_arg(args, void *)), ret, NULL, Err_Return);
				}	
				if(charary[i])
				    Json_Add_Obj_Arr(jsonp, Json_New_Str(charary[i]));
                break;
			case V_IMS:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((intary = va_arg(args, int *)), ret, NULL, Err_Return);
				}
				sprintf(str, "%d", intary[i]);
				Json_Add_Obj_Arr(jsonp, Json_New_Str(str));
                break;
			case V_SMI:
				LOG(DLOG_ERR, "Not Support type %d, key %s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;	
			case V_OBJ:
				if(i == 0)	
				{
					va_arg(args, void *);
					Nil_Gono((jsonary = va_arg(args, void *)), ret, NULL, Err_Return);
				}
				if(jsonary[i])
				    Json_Add_Obj_Arr(jsonp, jsonary[i]);
                break;
			default:
				LOG(DLOG_ERR, "unkown or unsupport type %d, pkey=%s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
        }
	}
	if(!check)	
		Err_Goto(ret, args, Err_Return);
    Json_Add_Obj_Obj(jso, key, jsonp);
	
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	if(check) LOG(DLOG_ERR, "Error: Set_Ary_Vargs!");
	return ret;
}


static void *Set_LIMS_Vargs(JSON *jso, va_list args)
{
	int i = 0, num = 0;
	void *ret = NULL;
	char *key = NULL;
	int  *value;
	char str[64] = {0};
    JSON *jsonp;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);	
	num = va_arg(args, int);
	value = va_arg(args, int *);
	Nil_Gono(value, ret, NULL, Err_Return);

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);
	for(i = 0; i < num; i++)
	{
		sprintf(str, "%d", value[i]);
		Json_Add_Obj_Arr(jsonp, Json_New_Str(str));
	}
	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: Set_LIMS_Vargs!");
	return ret;
}

static void *Set_LIMS_Vargs_With_Check(JSON *jso, va_list args)
{
	int i = 0, num = 0;
	void *ret = NULL;
	char *key = NULL;
	int check = 0;
	int  *value;
	char str[64] = {0};
    JSON *jsonp = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);	
	num = va_arg(args, int);
	value = va_arg(args, int *);
	Nil_Gono(value, ret, NULL, Err_Return);

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);
	for(i = 0; i < num; i++)
	{
		sprintf(str, "%d", value[i]);
		Json_Add_Obj_Arr(jsonp, Json_New_Str(str));
	}
	if(!check)	
		Err_Goto(ret, args, Err_Return);	
	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	if(check) LOG(DLOG_ERR, "Error: Set_LIMS_Vargs!");
	return ret;
}


static void *Set_LObj_Vargs(JSON *jso, va_list args)
{
	
	int i, num;
	void *ret = NULL;
	char *key = NULL;
    JSON *jsonp = NULL;
	JSON **jsonary = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);
	num = va_arg(args, int);
	jsonary = va_arg(args, void *);
	if(num) Nil_Gono(jsonary, ret, NULL, Err_Return);	

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);

	for(i = 0; i < num; i++)
	{
        Nil_Gono(jsonary[i], ret, NULL, Err_Return);	
	    Json_Add_Obj_Arr(jsonp, jsonary[i]);
	}

	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: Set_LObj_Vargs!");
	return ret;
}

static void *Set_LObj_Vargs_With_Check(JSON *jso, va_list args)
{
	
	int i, num;
	int check = 0;
	void *ret = NULL;
	char *key = NULL;
    JSON *jsonp = NULL;
	JSON **jsonary = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	Nil_Gono(key, ret, NULL, Err_Return);
	num = va_arg(args, int);
	jsonary = va_arg(args, void *);
	if(num) Nil_Gono(jsonary, ret, NULL, Err_Return);	

	if((JSON_T_OBJECT != Json_Get_Type(jso)))
	    Err_Goto(ret, NULL, Err_Return);
	Nil_Goto((jsonp = Json_New_Array()), Err_Return);

	for(i = 0; i < num; i++)
	{
        Nil_Gono(jsonary[i], ret, NULL, Err_Return);	
	    Json_Add_Obj_Arr(jsonp, jsonary[i]);
	}
	if(!check)	
		Err_Goto(ret, args, Err_Return);
	Json_Add_Obj_Obj(jso, key, jsonp);
	ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	if(check) LOG(DLOG_ERR, "Error: Set_LObj_Vargs!");
	return ret;
}


static void *Set_PObj_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	JSON_T jtype;
	JSON *obj = NULL;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
    key = va_arg(args, char *);
    obj = va_arg(args, JSON *);
	Nil_Gono(obj, ret, NULL, Err_Return);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);
	if(JSON_T_OBJECT != Json_Get_Type(obj))
	    Err_Goto(ret, NULL, Err_Return);

	if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Obj(jso, key, obj);
	else
		Json_Add_Obj_Arr(jso, obj);
	
	ret = args;
	return ret;
	
Err_Return:	
	LOG(DLOG_ERR, "Error: Set_PObj_Vargs key(%s)!", key);
	return ret;
}

static void *Set_PObj_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	char *key = NULL;
	JSON *obj = NULL;
	int check = 0;
	JSON_T jtype;
	
	Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
    key = va_arg(args, char *);
    obj = va_arg(args, JSON *);
	if(!check)
		Err_Goto(ret, args, Err_Return);	
	Nil_Gono(obj, ret, NULL, Err_Return);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);
	
	if(JSON_T_OBJECT != Json_Get_Type(obj))
	    Err_Goto(ret, NULL, Err_Return);

	if(JSON_T_OBJECT == jtype)
        Json_Add_Obj_Obj(jso, key, obj);
	else
		Json_Add_Obj_Arr(jso, obj);

	ret = args;
	return ret;
	
Err_Return:	
	if(check) LOG(DLOG_ERR, "Error: Set_PObj_Vargs_With_Check key(%s)!", key);
	return ret;
}

static void *Set_Obj_Vargs(JSON *jso, va_list args)
{
	void *ret = NULL;
	int i, type, num;
	char *key = NULL;
	JSON_T jtype;
    JSON *jsonp = NULL;

    Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	key = va_arg(args, char *);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);
	
    num = va_arg(args, int);
	if(num == 0)
        jsonp = va_arg(args, JSON *);
	else
	    Nil_Goto((jsonp = Json_New_Object()), Err_Return);
		
	for(i = 0; i < num; i++)
	{
	    type = va_arg(args, int);
		
		switch (type)
    	{
            case V_INT:
				Nil_Goto((args = ret = Set_Int_Vargs(jsonp,args)), Err_Return);
				break;
		    case V_INT64:
				Nil_Goto((args = ret = Set_Int64_Vargs(jsonp,args)), Err_Return);				
				break;
            case V_DBL:
				Nil_Goto((args = ret = Set_Dbl_Vargs(jsonp,args)), Err_Return);
				break;
            case V_STR:
				Nil_Goto((args = ret = Set_Str_Vargs(jsonp,args)), Err_Return);
				break;
			case V_IMS:
				Nil_Goto((args = ret = Set_IMS_Vargs(jsonp,args)), Err_Return);
				break;
            case V_SMI:
				Nil_Goto((args = ret = Set_SMI_Vargs(jsonp,args)), Err_Return);
				break;
			case V_ARY:
				Nil_Goto((args = ret = Set_Ary_Vargs(jsonp,args)), Err_Return);
				break;
			case V_OBJ:
				Nil_Goto((args = ret = Set_Obj_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LINT:
				Nil_Goto((args = ret = Set_LInt_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LSTR:
				Nil_Goto((args = ret = Set_LStr_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LIMS:
				Nil_Goto((args = ret = Set_LIMS_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LSMI:
				LOG(DLOG_ERR, "Not Support type %d, key %s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
			case V_LARY:
				Nil_Goto((args = ret = Set_LAry_Vargs(jsonp,args)), Err_Return);
				break;	
			case V_LOBJ:
				Nil_Goto((args = ret = Set_LObj_Vargs(jsonp,args)), Err_Return);
				break;	
		    case V_POBJ:
				Nil_Goto((args = ret = Set_PObj_Vargs(jsonp,args)), Err_Return);
				break;	
            default:
				LOG(DLOG_ERR, "unkown type %d, key %s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
        }
	}
	
	if(JSON_T_OBJECT == jtype)
		Json_Add_Obj_Obj(jso, key, jsonp);
	else
		Json_Add_Obj_Arr(jso, jsonp);		
	
    ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: Set_Obj_Vargs!");
	return ret;
}

static void *Set_Obj_Vargs_With_Check(JSON *jso, va_list args)
{
	void *ret = NULL;
	int i, type, num;
	int check = 0;
	char *key = NULL;
	JSON_T jtype;
    JSON *jsonp = NULL;

    Nil_Gono(jso, ret, NULL, Err_Return);
	jtype = Json_Get_Type(jso);
	check = va_arg(args, int);
	key = va_arg(args, char *);
	if((JSON_T_OBJECT != jtype) && (JSON_T_ARRAY != jtype))
	    Err_Goto(ret, NULL, Err_Return);
	if((JSON_T_OBJECT == jtype) && (NULL == key))
	    Err_Goto(ret, NULL, Err_Return);
	
    num = va_arg(args, int);
	if(num == 0)
        jsonp = va_arg(args, JSON *);
	else
	    Nil_Goto((jsonp = Json_New_Object()), Err_Return);
		
	for(i = 0; i < num; i++)
	{
	    type = va_arg(args, int);
		
		switch (type)
    	{
            case V_INT:
				Nil_Goto((args = ret = Set_Int_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
		    case V_INT64:
				Nil_Goto((args = ret = Set_Int64_Vargs_With_Check(jsonp,args)), Err_Return);				
				break;
            case V_DBL:
				Nil_Goto((args = ret = Set_Dbl_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
            case V_STR:
				Nil_Goto((args = ret = Set_Str_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_IMS:
				Nil_Goto((args = ret = Set_IMS_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
            case V_SMI:
				Nil_Goto((args = ret = Set_SMI_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_ARY:
				Nil_Goto((args = ret = Set_Ary_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_OBJ:
				Nil_Goto((args = ret = Set_Obj_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LINT:
				Nil_Goto((args = ret = Set_LInt_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LSTR:
				Nil_Goto((args = ret = Set_LStr_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LIMS:
				Nil_Goto((args = ret = Set_LIMS_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LSMI:
				LOG(DLOG_ERR, "Not Support type %d, key %s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
			case V_LARY:
				Nil_Goto((args = ret = Set_LAry_Vargs_With_Check(jsonp,args)), Err_Return);
				break;	
			case V_LOBJ:
				Nil_Goto((args = ret = Set_LObj_Vargs_With_Check(jsonp,args)), Err_Return);
				break;	
		    case V_POBJ:
				Nil_Goto((args = ret = Set_PObj_Vargs_With_Check(jsonp,args)), Err_Return);
				break;				
            default:
				LOG(DLOG_ERR, "unkown type %d, key %s", type, key);
				Err_Goto(ret , NULL, Err_Return);
				break;
        }
	}
	if(!check)
		Err_Goto(ret, args, Err_Return);
	
	if(JSON_T_OBJECT == jtype)
		Json_Add_Obj_Obj(jso, key, jsonp);
	else
		Json_Add_Obj_Arr(jso, jsonp);		
	
    ret = args;
	return ret;
	
Err_Return:	
	Json_Free(jsonp);
	if(check) LOG(DLOG_ERR, "Error: Set_Obj_Vargs!");
	return ret;
}

JSON *_Set_Obj_Vargs(int num, va_list args)
{
	int i, type;	
	JSON *jsonp = NULL;
	Nil_Goto((jsonp = Json_New_Object()), Err_Return);

    for (i = 0; i < num; i++)
    {
        type = va_arg(args, int);
        switch (type)
        {
            case V_INT:
				Nil_Goto((args = Set_Int_Vargs(jsonp,args)), Err_Return);
				break;
            case V_INT64:
				Nil_Goto((args = Set_Int64_Vargs(jsonp,args)), Err_Return);				
				break;
            case V_DBL:
				Nil_Goto((args = Set_Dbl_Vargs(jsonp,args)), Err_Return);
				break;
            case V_STR:
				Nil_Goto((args = Set_Str_Vargs(jsonp,args)), Err_Return);
				break;
			case V_IMS:
				Nil_Goto((args = Set_IMS_Vargs(jsonp,args)), Err_Return);
				break;
            case V_SMI:
				Nil_Goto((args = Set_SMI_Vargs(jsonp,args)), Err_Return);
				break;	
			case V_ARY:
				Nil_Goto((args = Set_Ary_Vargs(jsonp,args)), Err_Return);
				break;
			case V_OBJ:
				Nil_Goto((args = Set_Obj_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LINT:
				Nil_Goto((args = Set_LInt_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LSTR:
				Nil_Goto((args = Set_LStr_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LIMS:
				Nil_Goto((args = Set_LIMS_Vargs(jsonp,args)), Err_Return);
				break;
			case V_LSMI:
				LOG(DLOG_ERR, "Not Support type %d", type);
				Err_Goto(jsonp , NULL, Err_Return);
				break;
			case V_LARY:
				Nil_Goto((args = Set_LAry_Vargs(jsonp,args)), Err_Return);
				break;				
		    case V_LOBJ:
				Nil_Goto((args = Set_LObj_Vargs(jsonp,args)), Err_Return);
				break;	
			case V_POBJ:
				Nil_Goto((args = Set_PObj_Vargs(jsonp,args)), Err_Return);	
            default:
				LOG(DLOG_ERR, "unkown type %d", type);
				Err_Goto(jsonp , NULL, Err_Return);
				break;
        }
    }
	
	return jsonp;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: _Set_Obj_Vargs!");
	return jsonp;
}


JSON *_Set_Obj_Vargs_With_Check(int num, va_list args)
{
	int i, type;	
	JSON *jsonp = NULL;
	Nil_Goto((jsonp = Json_New_Object()), Err_Return);

    for (i = 0; i < num; i++)
    {
        type = va_arg(args, int);		
        switch (type)
        {
            case V_INT:
				Nil_Goto((args = Set_Int_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
            case V_INT64:
				Nil_Goto((args = Set_Int64_Vargs_With_Check(jsonp,args)), Err_Return);				
				break;
            case V_DBL:
				Nil_Goto((args = Set_Dbl_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
            case V_STR:
				Nil_Goto((args = Set_Str_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_IMS:
				Nil_Goto((args = Set_IMS_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
            case V_SMI:
				Nil_Goto((args = Set_SMI_Vargs_With_Check(jsonp,args)), Err_Return);
				break;	
			case V_ARY:
				Nil_Goto((args = Set_Ary_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_OBJ:
				Nil_Goto((args = Set_Obj_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LINT:
				Nil_Goto((args = Set_LInt_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LSTR:
				Nil_Goto((args = Set_LStr_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LIMS:
				Nil_Goto((args = Set_LIMS_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_LSMI:
				LOG(DLOG_ERR, "Not Support type %d", type);
				Err_Goto(jsonp , NULL, Err_Return);
				break;
			case V_LARY:
				Nil_Goto((args = Set_LAry_Vargs_With_Check(jsonp,args)), Err_Return);
				break;				
		    case V_LOBJ:
				Nil_Goto((args = Set_LObj_Vargs_With_Check(jsonp,args)), Err_Return);
				break;
			case V_POBJ:
				Nil_Goto((args = Set_PObj_Vargs_With_Check(jsonp,args)), Err_Return);
				break;	
            default:
				LOG(DLOG_ERR, "unkown type %d", type);
				Err_Goto(jsonp , NULL, Err_Return);
				break;
        }
    }
	
	return jsonp;
	
Err_Return:	
	Json_Free(jsonp);
	LOG(DLOG_ERR, "Error: _Set_Obj_Vargs!");
	return jsonp;
}

/*
 *  {"nx":[1,2],"value":[{"ssid":"xx","eyp":"xx"},{"ssid":"xx","eyp":"xx"}],"channel":1}
 *	ret = Create_Json(3,
 *                                     V_ARY, "nx",     2,
 *	                                   V_INT, NULL,     wifi.nx1,
 *	                                   V_INT, NULL,     wifi.nx2,
 *                                     V_ARY, "value",  2,
 *                                     V_OBJ, NULL,     2,
 *                                     V_STR, "ssid",   wifi0_ssid0.ssid,  
 *                                     V_STR, "eyp",    wifi0_ssid0.eyp, 
 *                                     V_OBJ, NULL,     2,
 *                                     V_STR, "ssid",   wifi0_ssid1.ssid,  
 *                                     V_STR, "eyp",    wifi0_ssid1.eyp, 
 *	                                   V_INT, "channel",     wifi.channel,
 */
char *Create_Json_String(int *len, int num, ...)
{
    va_list args;
	char *body = NULL;
    JSON *data = NULL;
    va_start(args, num);
    data = _Set_Obj_Vargs(num, args);
    va_end(args);
	body = Json_Obj_To_String(data, len);
	Json_Free(data);
	return body;
}

char *Create_Json_String_With_Check(int *len, int num, ...)
{
    va_list args;
	char *body = NULL;
    JSON *data = NULL;
    va_start(args, num);
    data = _Set_Obj_Vargs_With_Check(num, args);
    va_end(args);
	body = Json_Obj_To_String(data, len);
	Json_Free(data);
	return body;
}

JSON *Create_Json(int num, ...)
{
    va_list args;
    JSON *data = NULL;
    va_start(args, num);
    data = _Set_Obj_Vargs(num, args);
    va_end(args);
    return data;
}

JSON *Create_Json_With_Check(int num, ...)
{
    va_list args;
    JSON *data = NULL;
    va_start(args, num);
    data = _Set_Obj_Vargs_With_Check(num, args);
    va_end(args);
    return data;
}


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
