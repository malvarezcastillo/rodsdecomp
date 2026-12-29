local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.6
MapInfo.Camera.Z0 = -4.8
MapInfo.Camera.X1 = 10
MapInfo.Camera.Z1 = 7.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.7,
  Y0 = -2,
  Z0 = 0,
  X1 = -0.9,
  Y1 = 2,
  Z1 = 7,
  Action = 0,
  MapType = 28,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -4.7,
  X1 = 10,
  Y1 = 2,
  Z1 = -4.9,
  Action = 0,
  MapType = 28,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2,
  Y0 = -2,
  Z0 = 7.2,
  X1 = 7,
  Y1 = 2,
  Z1 = 7.4,
  Action = 0,
  MapType = 28,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 0,
  Z = 2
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(151) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2806.lbn",
    X = 1.9883,
    Y = 0.0078,
    Z = -0.8015
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.9749,
  Y = 0.0078,
  Z = -3.6628
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.5298,
  Y = 0.0078,
  Z = -2.2622
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.4958,
  Y = 0.0078,
  Z = 0.2756
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.3337,
  Y = 0.0078,
  Z = -1.4888
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.7563,
  Y = 0.0078,
  Z = 1.854
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 13}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 7
if SearchPartyMember(4) == true and SearchPartyMember(3) == true and CheckGameFlag(1328) == true and CheckGameFlag(1329) == false then
  RegistFieldStartScript("/script/sub02/sub_0057e.lbn")
end
SetFieldBgmNo(4)
