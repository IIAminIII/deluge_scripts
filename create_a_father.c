string standalone.create_a_father()
{
			father_map = {
					"Email": "mizan@gmail.com",
					"Gender": "Male",
					"Name": "Mizan",
					"Date_of_Birth": "1980-08-20",
					"Contact_No": "09127628131",
					"Secondary_Email": "harun23@gmail.com"
				  };
			email = father_map.get("Email");
	
		// 	( TEXT module , TEXT criteria , ? NUMBER page , ? NUMBER perPage , ? KEY-VALUE optionalDataMap , ? TEXT connections )
			searchMap = zoho.crm.searchRecords("Father","(Email:equals:"+email+")");


			if(searchMap.size() >= 1){
				return {"data" : null,"error" : "error","message":"Email already exist!"};
			}
			
			rsp = zoho.crm.createRecord("Father", father_map);
			
			return {"data" : rsp,"error" : null,"message":"New father has been created"};
}