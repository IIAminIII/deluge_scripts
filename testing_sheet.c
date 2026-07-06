string standalone.test_sheet_creation()
{
	user_list = {"Tanveer", "Raihan", "Rahul", "Towmir", "Ridwan", "Rakib", "Shawon", "Shezan", "Aminul", "Siam"};
	date_list = {"29-Oct-2025", "23-Oct-2025", "20-Oct-2025", "9-Oct-2025", "9-Nov-2025", "27-Jan-2025", "19-Sep-2025"};
	header = Map();
	header.put("Accept", "application/vnd.api+json");
	data = Map();
	data_param1 = Map();
	att_param1 = Map();
	att_param1.put("name", "new users worksheet");
	att_param1.put("service_type", "zohosheet");
	att_param1.put("parent_id", "bilas6aea095ff4ea4f78941d4738d1f635cf");
	data_param1.put("attributes", att_param1);
	data_param1.put("type", "files");
	data.put("data", data_param1);
	response = invokeurl
		[url:"https://www.zohoapis.com/workdrive/api/v1/files"
				  type:POST
			parameters:data.toString()
			   headers:header
			connection:"zoho_workdrive_conn"];
	info response;
	sheet_data = response.get("data");
	if (sheet_data != null)
	{
		resource_id = sheet_data.get("id");
		paramMap = Map();
		paramMap.put('method', 'cells.content.set');
		data_list = List();
		column_index = 2;
		row_index = 2;
	for each
		date in date_list
		{
			dataMap1 = Map();
			dataMap1.put('worksheet_id', "0#");
			dataMap1.put('content', date);
			dataMap1.put('row', row_index);
			dataMap1.put('column', 1);
			data_list.add(dataMap1);
			row_index = row_index + 1;
		}
		for each
			user in user_list
			{
				dataMap1 = Map();
				dataMap1.put('worksheet_id', "0#");
				dataMap1.put('content', user);
				dataMap1.put('row', 1);
				dataMap1.put('column', column_index);
				data_list.add(dataMap1);
				column_index = column_index + 1;
			}
		paramMap.put('data', data_list);
		response = invokeurl
			[url:"https://sheet.zoho.com/api/v2/" + resource_id
					  type:POST
				parameters:paramMap
				connection:"zoho_sheet"];
		info response;
		info resource_id;
		header = Map();
		header.put("Accept", "application/vnd.api+json");
		param_map = {"data" : {"attributes" : {"resource_id" : resource_id, "shared_type" : "everyone", "role_id" : "34"}, "type" : "permissions"}};
		response = invokeurl
			[url:"https://www.zohoapis.com/workdrive/api/v1/permissions"
					  type:POST
				parameters:param_map.toString()
				   headers:header
				connection:"zoho_workdrive_conn"];
		data = ifNull(response.get("data"), "");
		link = ifNull(data.get("attributes").get("permalink"), "");
		info link;
	}
	return "success";
}