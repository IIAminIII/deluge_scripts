string standalone.view_email()
{
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/6230848000050779068/Emails/751d08eb2fd69635baa9350db49fae0d59146907ca83369e1242c4b2459fa595"
    	type: GET
    	connection : "crm_module"
    ];
	info record;
	return "success";
}