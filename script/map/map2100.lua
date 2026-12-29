local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
local local2 = 0
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = -4.949999999999999
MapInfo.Camera.Z1 = -5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.9,
  Y0 = -2,
  Z0 = -15,
  X1 = -4.7,
  Y1 = 2,
  Z1 = -5,
  Action = 0,
  MapType = 21,
  MapNo = 1,
  PosNo = -1
}
if GetGameProgress() == 401 and CheckGameFlag(78) == false and CheckGameFlag(77) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -15,
    Y0 = -2,
    Z0 = -4.9,
    X1 = -5,
    Y1 = 2,
    Z1 = -4.7,
    Action = 2,
    Script = "/script/event/evt_0435.lbn",
    GameProgL = 401,
    GameProgH = 401,
    EnableFlag = -1,
    DisableFlag = -1
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -15,
    Y0 = -2,
    Z0 = -4.9,
    X1 = -5,
    Y1 = 2,
    Z1 = -4.7,
    Action = 0,
    MapType = 21,
    MapNo = 3,
    PosNo = -1
  }
end
if CheckGameFlag(996) == true and CheckGameFlag(1000) == false and SearchPartyMember(3) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -9.8053,
    Y = 0.0078,
    Z = -8.374,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub02/sub_0053h.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = -1,
    DisableFlag = 1000
  }
end
if CheckGameFlag(1439) == false and CheckGameFlag(1436) == true and SearchPartyMember(2) == true then
  if GetChrType(1) == 2 then
    local2 = 1
  else
    local2 = 2
  end
  if GetJobLevel(local2) >= 30 then
    local1 = local1 + 1
    MapInfo.Area[local1] = {
      Type = 0,
      X = -7.7515,
      Y = 0.0078,
      Z = -8.7017,
      Radius = 1.5,
      Action = 2,
      Script = "/script/sub02/sub_0069g.lbn",
      GameProgL = -1,
      GameProgH = 2000,
      EnableFlag = -1,
      DisableFlag = 1439
    }
  end
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -8.0933,
  Y = 0.0078,
  Z = -6.9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(140) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2100.lbn",
    X = -6.8496,
    Y = 0.0078,
    Z = -9.5202
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -13,
  Y = 0.0078,
  Z = -13
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.5,
  Y = 0.0078,
  Z = -13
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -12.4,
  Y = 0.0078,
  Z = -9.6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.5,
  Y = 0.0078,
  Z = -7.8
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.7,
  Y = 0.0078,
  Z = -9.2
}
MapInfo.PopPosNum = local1
if GetGameProgress() == 401 and CheckGameFlag(76) == true and CheckGameFlag(77) == false then
  RegistFieldStartScript("/script/event/evt_0434.lbn")
end
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 60}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = -6.72,
    EfcPosY = 0.38,
    EfcPosZ = -10,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -10.06,
    EfcPosY = 0.38,
    EfcPosZ = -6.69,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
