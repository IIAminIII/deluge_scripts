string standalone.getting_root_domain_from_email(string email)
{
	domain = email.getSuffix("@");
		response = invokeUrl [
		url: "https://mxtoolbox.com/api/v1/domain/"+domain
		type: GET
		connection: "dns_look_up"
	];
	if(response != null){
		for each data in response
        {
			if(data.get("Command") == "dns"){
				root_domain = ifNull(data.get("Address"),"");
				return root_domain;
			}
        }
	}
	return "success";
}