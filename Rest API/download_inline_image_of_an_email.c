string standalone.download_inline_image_of_an_email()
{
record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/6230848000050779068/Emails/actions/download_inline_images?message_id=751d08eb2fd69635baa9350db49fae0d46b4c282e3228780073ee43975d88be1&user_id=6230848000000459001&id=5cde0a1bfb956a90f4bb096961ae0d9b06d3d71bbff87dfb04f3ddf4e70ffdd8c4c1b7b21f5f7cd8a86046645e1db52dbf568142c09c3a772556b0a04b0c339d32edde086f5ccf5ec3c23e3b5172a6c37f9b3c83ee6cd6947776865631ed7b5e0e1d925ae4930687c643e8abe1ed9b7aaae085348b4fa5747a6c574979cf66b73dbd532147147bfab1019dc2181b23fc862d73b51b7a7ea2deffa5502e7e2e73"
    	type: GET
    	connection : "crm_module"
    ];
	info record;
	return "success";
}