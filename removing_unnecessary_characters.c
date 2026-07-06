string standalone.removing_unnecessary_characters(String phone,String mobile, int lead_id)
{
	phone_num = phone.getAlphaNumeric().removeAllAlpha();
	
	if(phone_num.length() == 11 &&  phone_num.startsWith("0") == true){
		new_phone = "88"+phone_num;
		info new_phone;
	}
	else if(phone_num.length() == 10){
		new_phone = "880"+phone_num;
		info new_phone;
	}
	else if(phone_num.length() == 13 && phone_num.startsWith("880") == true){
		info "valid number format no need to change";
	} 
	else {
		info "invalid number";
	}
	
	mobile_num = mobile.getAlphaNumeric().removeAllAlpha();
	
		
	if(mobile_num.length() == 11 &&  mobile_num.startsWith("0") == true){
		new_mobile = "88"+mobile_num;
		info new_mobile;
	}
	else if(mobile_num.length() == 10){
		new_mobile = "880"+mobile_num;
		info new_mobile;
	}
	else if(mobile_num.length() == 13 && mobile_num.startsWith("880") == true){
		info "valid number format no need to change";
	} 
	else {
		info "invalid number";
	}
	
	lead_map = {
		"Mobile" : new_mobile,
		"Phone" : new_phone
	};
	
	
	info zoho.crm.updateRecord("Leads", lead_id, lead_map);
	
	
	return "success";
}