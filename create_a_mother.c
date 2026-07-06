string standalone.create_a_mother()
{
		mother_map = {
				"Email": "Saima@gmail.com",
				"Gender": "Female",
				"Name": "Saima",
				"Date_of_Birth": "2005-08-18",
				"Contact_No": "21312411",
				"Husband": {
				  "name": "Kevin",
				  "id": "6230848000042450756"
				}	
			};
			
			email = mother_map.get("Email");
	
		// 	( TEXT module , TEXT criteria , ? NUMBER page , ? NUMBER perPage , ? KEY-VALUE optionalDataMap , ? TEXT connections )
			searchMap = zoho.crm.searchRecords("Mother","(Email:equals:"+email+")");


			if(searchMap.size() >= 1){
				return {"data" : null,"error" : "error","message":"Email already exist!"};
			}
			
			rsp = zoho.crm.createRecord("Mother", mother_map);
			
			return {"data" : rsp,"error" : null,"message":"New mother has been created"};
}