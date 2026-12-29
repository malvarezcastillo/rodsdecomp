local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
local local2 = 0
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.88,
  Y = 0,
  Z = 0.96,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.4,
  Y = 0.0078,
  Z = 0.25
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 14,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/guild/gld_mgc.lbn",
  X = 0.25,
  Y = 0.0078,
  Z = -1.05,
  Rot = 1
}
if CheckGameFlag(1322) == true and CheckGameFlag(1324) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 88,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0056a.lbn",
    X = -0.95361,
    Y = 0.0078,
    Z = 0.28466,
    Rot = 1
  }
end
local local3 = false
local local4 = false
local local5 = 0
if SearchPartyMember(4) == true then
  if GetChrType(1) == 4 then
    local2 = 1
  else
    local2 = 2
  end
  if GetGameProgress() >= 501 and GetJobLevel(local2) >= 30 then
    if GetQuestID() == -1 and CheckGameFlag(1420) == false then
      RegistFieldStartScript("/script/sub02/sub_0067e.lbn")
      local3 = true
      local5 = 1
    else
      if CheckGameFlag(1422) == false and CheckGameFlag(1424) == true then
        RegistFieldStartScript("/script/sub02/sub_0067c.lbn")
        local4 = true
        local5 = 1
      else
      end
    end
  end
end
if GetGameProgress() >= 501 and local4 == false and (local3 == true or CheckGameFlag(1420) == true and CheckGameFlag(1422) == false) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 1,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0067d.lbn",
    X = 0.836914,
    Y = 0.007812,
    Z = -0.275391,
    Rot = 0
  }
end
local local6 = false
if CheckGameFlag(1422) == true and CheckGameFlag(984) == true and SearchPartyMember(4) == true and GetQuestID() == -1 and CheckGameFlag(980) == false then
  RegistFieldStartScript("/script/sub02/sub_0051e.lbn")
  local6 = true
end
if local6 == true or CheckGameFlag(980) == true and CheckGameFlag(982) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 97,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub02/sub_0051a.lbn",
    X = -0.3,
    Y = 0.0078,
    Z = 0.6,
    Rot = 1
  }
end
if CheckGameFlag(982) == true and CheckGameFlag(992) == true and (CheckGameFlag(988) == true or SearchPartyMember(4) == true) and CheckGameFlag(990) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 98,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub02/sub_0052a.lbn",
    X = 0.684082,
    Y = 0.007812,
    Z = -0.432617,
    Rot = 0
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 85,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0082a.lbn",
  X = -0.319336,
  Y = 0.007812,
  Z = -0.360352,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 86,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0071a.lbn",
  X = -0.558105,
  Y = 0.007812,
  Z = -0.108398,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 13,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0041a.lbn",
  X = 1.064062,
  Y = 0.00781,
  Z = -0.007666,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if local6 == true then
  SetFieldBgmNo(13)
elseif local5 == 1 then
  SetFieldBgmNo(2)
else
  SetFieldBgmNo(9)
end
