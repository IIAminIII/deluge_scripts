string button.creating_doc_and_attaching(String contact_id)
{
base_url = "https://www.zohoapis.com";
contact = zoho.crm.getRecordById("Contacts",contact_id);
name = ifnull(contact.get("Last_Name"),"");
email = ifnull(contact.get("Email"),"");
phone = ifnull(contact.get("Phone"),"");
htmltext = "<html><body>" + "<b>First Name:</b> " + name + "<br>" + "<b>Message:</b> " + "Basic Info Doc" + "<br>" + "<b>Email:</b> " + email + "<br>" + "<b>Phone:</b> " + phone + "<br>" + "</body></html>";
file = htmltext.toFile("" + name + ".html");
param_map = {"paramName":"content","content":file};
writer_response = invokeurl
[
	url :base_url + "/writer/api/v1/documents"
	type :POST
	files:param_map
	connection:"zoho_writer"
];
if(writer_response != null)
{
	document_id = ifnull(writer_response.get("document_id"),"");
	downloaded_document = invokeurl
	[
		url :base_url + "/writer/api/v1/documents/" + document_id + "?format=pdf"
		type :GET
		connection:"zoho_writer"
	];
	if(downloaded_document != null)
	{
		info zoho.crm.attachFile("Contacts",contact_id,downloaded_document);
		downloaded_document.setParamName("file");
		response = invokeurl
		[
			url : base_url + "/crm/v2.1/files"
			type :POST
			files:downloaded_document
			connection:"crm_module"
		];
		if(response != null)
		{
			fid = ifnull(response.get("data").get(0).get("details").get("id"),"");
			payload = {"data":{{"from":{"email":zoho.adminuserid},"to":{{"email":"aminalislam4223@gmail.com"}},"subject":"Information of " + name + "","attachments":{{"id":fid}}}}};
			sendmail = invokeurl
			[
				url : base_url + "/crm/v2.1/Contacts/" + contact_id + "/actions/send_mail"
				type :POST
				parameters:payload.toString()
				connection:"crm_module"
			];
			info sendmail;
		}
	}
}
return {"Message":"Successfully Attached file","Error":null};
}