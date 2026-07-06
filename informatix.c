string standalone.informatix_task(Int Lead_Id)
{
	paramMap = Map();
	paramMap.put('method', 'worksheet.records.fetch');
	paramMap.put('worksheet_name', 'Postcode');
	paramMap.put('column_names', 'Post Code,BRANCH');
	resourceId = "bilas38fe0a10b2e846cdac18e21013671393";
	response = invokeurl
		[url:"https://sheet.zoho.com/api/v2/" + resourceId
			parameters:paramMap
				  type:POST
			connection:"zoho_sheet"];
	postcodes = response.get("records");
	info postcodes;

	user = {"DM" : "Darren Mann", "LR" : "Liam Richmond", "SP" : "Steve Park", "KM" : "Kahlia Murray", "GT" : "George Thomas"};
	allocation_map = {"Service & Certification__Brisbane" : "SP", "Service & Certification__Sunshine Coast" : "SP", "Service & Certification__Rockhampton" : "LR", "Service & Certification__Townsville" : "LR", "Service & Certification__Interstate" : "SP", "Service & Certification__Overseas / Void" : "DM", "System Solutions__Brisbane" : "GT", "System Solutions__Sunshine Coast" : "GT", "System Solutions__Rockhampton" : "LR", "System Solutions__Townsville" : "LR", "System Solutions__Interstate" : "GT", "System Solutions__Overseas / Void" : "DM", "Boxed Items__Brisbane" : "KM", "Boxed Items__Sunshine Coast" : "KM", "Boxed Items__Rockhampton" : "KM", "Boxed Items__Townsville" : "KM", "Boxed Items__Interstate" : "KM", "Boxed Items__Overseas / Void" : "KM"};
	product_category_map = {
		"Accessories" : "Service & Certification",
		"Animal & Crop Weighing" : "Boxed Items",
		"Balances" : "Boxed Items",
		"Container Handling" : "System Solutions",
		"Continuous/Belt Weighing" : "System Solutions",
		"Counting Scales" : "Boxed Items",
		"Front End Loader Scales" : "System Solutions",
		"Hazardous Area" : "Boxed Items",
		"Indicators, Terminals & Displays" : "Service & Certification",
		"Industrial weighing" : "Boxed Items",
		"Inspection" : "Boxed Items",
		"Loadcells" : "Service & Certification",
		"Medical & Health" : "Boxed Items",
		"NMI Trade Verifiable Scales" : "Service & Certification",
		"On-Board weighing" : "System Solutions",
		"Retail" : "Boxed Items",
		"Software" : "System Solutions",
		"Truck Scales & Weighbridges" : "System Solutions",
		"Waterproof Scales" : "Boxed Items"
	};
	post_code_map = Map();
for each
	data in postcodes
	{
		post_code = ifNull(data.get("Post Code"), "");
		branch = ifNull(data.get("BRANCH"), "");
		post_code_map.put(post_code, branch);
	}
// info post_code_map;
lead = zoho.crm.getRecordById("Leads", Lead_Id);
post_code = ifNull(lead.get("Post_Code"), "");
if (post_code_map.get(post_code) != null)
{
	state = post_code_map.get(post_code);
}
else
{
	if (post_code.length() == 4)
	{
		state = "Interstate";
	}
	else
	{
		state = "Overseas / Void";
	}
}
info{"state" : state};
product = ifNull(lead.get("Products"), "");
category = ifNull(product_category_map.get(product), "");
info{"category" : category};
if (category == "Boxed Items" && state != "Overseas / Void")
{
	return "KM";
}
search_criteria = category + "__" + state;
info{"search_criteria" : search_criteria};
assignee = ifNull(allocation_map.get(search_criteria), "");
info{"assignee" : assignee};
return "success";
}