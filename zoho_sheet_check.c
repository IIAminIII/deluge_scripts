void automation.Create_excel_sheet_in_zoho_workdrive()
{
	header = Map();
	header.put("Accept", "application/vnd.api+json");
	data = Map();
	data_param1 = Map();
	att_param1 = Map();
	att_param1.put("name", "karim_test_work");
	att_param1.put("service_type", "zohosheet");
	att_param1.put("parent_id", "t3l7nc95bb9438c284983bda79ac884502c64");
	data_param1.put("attributes", att_param1);
	data_param1.put("type", "files");
	data.put("data", data_param1);
	response = invokeurl
		[url:"https://www.zohoapis.com/workdrive/api/v1/files"
				  type:POST
			parameters:data.toString()
			   headers:header
			connection:"sheet_connection"];
	info response;
	sheet_data = response.get("data");
	if (sheet_data != null)
	{
		workdrive_sheet_id = sheet_data.get("id");
		paramMap = Map();
		paramMap.put('method', 'cells.content.set');
		dataList = List();
		name_list = {"Tanveer", "Raihan", "Rahul", "Towmir", "Ridwan", "Rakib", "Shawon", "Shezan", "Aminul", "Siam"};
		date_list = {"29-Oct-2025", "23-Oct-2025", "20-Oct-2025", "9-Oct-2025", "9-Nov-2025", "27-Jan-2025", "19-Sep-2025"};
		column_index = 2;
		row_index = 2;
		if (date_list.size() > 0)
		{
		for each
			date in date_list
			{
				dataMap1 = Map();
				dataMap1.put('worksheet_id', "0#");
				dataMap1.put('content', date);
				dataMap1.put('row', row_index);
				dataMap1.put('column', 1);
				dataList.add(dataMap1);
				row_index = row_index + 1;
			}
		}
		if (name_list.size() > 0)
		{
		for each
			name in name_list
			{
				dataMap1 = Map();
				dataMap1.put('worksheet_id', "0#");
				dataMap1.put('content', name);
				dataMap1.put('row', 1);
				dataMap1.put('column', column_index);
				dataList.add(dataMap1);
				column_index = column_index + 1;
			}
		}
		paramMap.put('data', dataList);
		response = invokeurl
			[url:"https://sheet.zoho.com/api/v2/" + workdrive_sheet_id
					  type:POST
				parameters:paramMap
				connection:"sheet_connection"];
		info response;
		update_data = Map();
		data_param = Map();
		att_param = Map();
		att_param.put("status", "1");
		data_param.put("attributes", att_param);
		data_param.put("type", "files");
		update_data.put("data", data_param);
		info update_data;
		readyRes = invokeurl
			[url:"https://www.zohoapis.com/workdrive/api/v1/files/" + workdrive_sheet_id
					  type:PATCH
					  body:update_data.toString()
				   headers:header
				connection:"sheet_connection"];
		info readyRes;
	}
}