namespace tiddl {
    struct User {
        userId: int
        email: str
        countryCode: str
        fullName: Optional[str]
        firstName: Optional[str]
        lastName: Optional[str]
        nickname: Optional[str]
        username: str
        address: Optional[str]
        city: Optional[str]
        postalcode: Optional[str]
        usState: Optional[str]
        phoneNumber: Optional[str]
        birthday: Optional[int | str]
        channelId: int
        parentId: int
        acceptedEULA: bool
        created: int | str
        updated: int | str
        facebookUid: Optional[int] = None
        appleUid: Optional[str] = None
        googleUid: Optional[str] = None
        bool accountLinkCreated;
        bool emailVerified;
        bool newUser;
	};
	struct AuthResponse {
    	User *user;
    	std::string scope;
    	std::string clientName;
    	std::string tokenType;
    	std::string accessToken;
    	int expiresIn;
    	int userId;
	};

class AuthResponseWithRefresh(AuthResponse):
    refresh_token: str


class AuthDeviceResponse(BaseModel):
    deviceCode: str
    userCode: str
    verificationUri: str
    verificationUriComplete: str
    expiresIn: int
    interval: int
};
