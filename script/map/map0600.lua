local local1 = 0
local local2 = 9
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
if GetGameProgress() == 506 or GetGameProgress() == 1410 and CheckGameFlag(1642) == false and CheckGameFlag(1638) == true and SearchPartyMember(2) == true and SearchPartyMember(1) == true then
elseif GetGameProgress() == 1411 and CheckGameFlag(1650) == false and SearchPartyMember(1) == true and SearchPartyMember(4) == true then
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0.65,
    Y = 0,
    Z = 1.7,
    Radius = 0.2,
    Action = 1,
    MapType = 92,
    MapNo = 0,
    PosNo = 0
  }
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0.35,
    Y = 0,
    Z = -1.45,
    Radius = 0.2,
    Action = 1,
    MapType = 6,
    MapNo = 1,
    PosNo = 1
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.4487,
  Y = 0.0078,
  Z = 1.167
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.3,
  Y = 0.0078,
  Z = 0.12
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1,
  Y = 0.15,
  Z = -1.4
}
MapInfo.PosNum = local1
if GetGameProgress() == 403 then
  RegistFieldStartScript("/script/event/evt_0405.lbn")
elseif GetGameProgress() == 406 then
  RegistFieldStartScript("/script/event/evt_0410.lbn")
elseif GetGameProgress() == 407 and CheckGameFlag(28) == true then
  RegistFieldStartScript("/script/event/evt_0411.lbn")
elseif GetGameProgress() == 409 then
  RegistFieldStartScript("/script/event/evt_0414.lbn")
elseif GetGameProgress() == 410 and CheckGameFlag(29) == true then
  RegistFieldStartScript("/script/event/evt_0415.lbn")
elseif GetGameProgress() == 500 then
  RegistFieldStartScript("/script/event/evt_0500.lbn")
elseif GetGameProgress() == 503 then
  RegistFieldStartScript("/script/event/evt_0512.lbn")
elseif GetGameProgress() == 504 and CheckGameFlag(849) == false then
  RegistFieldStartScript("/script/sub01/sub_0045j.lbn")
  local2 = 13
elseif GetGameProgress() == 504 and CheckGameFlag(845) == true and CheckGameFlag(825) == false then
  RegistFieldStartScript("/script/sub01/sub_0044e.lbn")
  local2 = 13
elseif GetGameProgress() == 504 and CheckGameFlag(827) == true and CheckGameFlag(999) == false then
  RegistFieldStartScript("/script/sub02/sub_0053g.lbn")
  local2 = 13
elseif CheckGameFlag(997) == true and GetGameProgress() == 504 then
  RegistFieldStartScript("/script/event/evt_0501.lbn")
elseif GetGameProgress() == 506 then
  RegistFieldStartScript("/script/event/evt_0505.lbn")
elseif GetGameProgress() == 507 and CheckGameFlag(1972) == true then
  RegistFieldStartScript("/script/event/evt_0514.lbn")
elseif GetGameProgress() == 600 and CheckGameFlag(1941) == true and CheckGameFlag(1944) == false then
  RegistFieldStartScript("/script/sub02/sub_0055a.lbn")
  local2 = 13
elseif GetGameProgress() == 600 and CheckGameFlag(1947) == true then
  RegistFieldStartScript("/script/event/evt_0601.lbn")
elseif GetGameProgress() == 604 then
  RegistFieldStartScript("/script/event/evt_0608.lbn")
elseif GetGameProgress() == 700 then
  RegistFieldStartScript("/script/event/evt_0700.lbn")
elseif GetGameProgress() == 900 then
  RegistFieldStartScript("/script/event/evt_0900.lbn")
elseif GetGameProgress() == 1400 and CheckGameFlag(84) == false then
  RegistFieldStartScript("/script/event/goto_clearsave.lbn")
elseif CheckGameFlag(1437) == true and GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(845) == true and CheckGameFlag(1333) == false and SearchPartyMember(2) == true then
  local2 = 13
  RegistFieldStartScript("/script/sub02/sub_0064b.lbn")
elseif CheckGameFlag(1429) == true and GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1007) == false and SearchPartyMember(3) == true then
  local2 = 9
  RegistFieldStartScript("/script/sub02/sub_0054g.lbn")
elseif CheckGameFlag(1422) == true and GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(984) == false and SearchPartyMember(4) == true then
  local2 = 13
  RegistFieldStartScript("/script/sub02/sub_0051g.lbn")
elseif GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1327) == false and SearchPartyMember(4) == true and SearchPartyMember(3) == true then
  local2 = 13
  RegistFieldStartScript("/script/sub02/sub_0057b.lbn")
end
local1 = 0
if GetGameProgress() == 506 or CheckGameFlag(1947) == true and GetGameProgress() == 600 then
elseif GetGameProgress() == 1410 and CheckGameFlag(1642) == false and CheckGameFlag(1638) == true and SearchPartyMember(2) == true and SearchPartyMember(1) == true then
elseif GetGameProgress() == 1411 and CheckGameFlag(1650) == false and SearchPartyMember(1) == true and SearchPartyMember(4) == true then
else
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 18,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/guild/gld_kafra.lbn",
    X = -1.47,
    Y = 0.0078,
    Z = -0.2544,
    Rot = 1
  }
  if GetGameProgress() >= 601 and GetGameProgress() <= 603 or GetGameProgress() >= 605 and GetGameProgress() < 700 then
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = 46,
      Size = 2,
      Attr = 2,
      ScriptName = "/script/event/guildnpc_00.lbn",
      X = 0.2288,
      Y = 0.0078,
      Z = -0.7244,
      Rot = 0
    }
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = 66,
      Size = 2,
      Attr = 2,
      ScriptName = "/script/event/guildnpc_01.lbn",
      X = 0.51,
      Y = 0.0078,
      Z = -0.56,
      Rot = 0
    }
  end
  if IsGuildMember(2) == true then
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = 2,
      Size = 2,
      Attr = 3,
      ScriptName = "/script/event/mes_rucify.lbn",
      X = -0.843,
      Y = 0.0078,
      Z = -0.4,
      Rot = 1
    }
  end
  if GetGameProgress() < 601 and IsGuildMember(4) == true or GetGameProgress() >= 700 and IsGuildMember(4) == true then
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = 4,
      Size = 2,
      Attr = 3,
      ScriptName = "/script/event/mes_liciru.lbn",
      X = 0.612158,
      Y = 0.007812,
      Z = 0.728867,
      Rot = 0
    }
  end
  if IsGuildMember(3) == true then
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = 3,
      Size = 2,
      Attr = 3,
      ScriptName = "/script/event/mes_viseruk.lbn",
      X = -0.48,
      Y = 0.0078,
      Z = 1.265,
      Rot = 1
    }
  end
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 420 then
  SetFieldBgmNo(23)
elseif GetGameProgress() == 700 then
  SetFieldBgmNo(17)
elseif GetGameProgress() == 803 then
  SetFieldBgmNo(14)
elseif GetGameProgress() == 901 and CheckGameFlag(27) == true or GetGameProgress() == 902 and CheckGameFlag(27) == true then
elseif GetGameProgress() == 1200 then
  SetFieldBgmNo(21)
elseif GetGameProgress() == 1400 and CheckGameFlag(84) == false then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(local2)
end
