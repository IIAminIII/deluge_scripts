string standalone.download_email_attachment()
{
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/6230848000050779068/Emails/actions/download_attachments?message_id=751d08eb2fd69635baa9350db49fae0d41a30b756d27d25b7ecb80bba3e70f34&user_id=6230848000000459001&id=3c193ac94b802d36d487415f7fbb8c2af6595fe79b03457ed4af49b869ae79ba6724eeee74d0169fe4e8eaacc64a5fbbea8583b05caedacb8dde4480639a10af&name=code.png"
    	type: GET
    	connection : "crm_module"
    ];
	info record;
	return "success";
}