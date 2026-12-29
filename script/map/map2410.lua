local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.5
MapInfo.Camera.Z0 = 4.3
MapInfo.Camera.X1 = 8.5
MapInfo.Camera.Z1 = 9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = -2.5,
  Z0 = 4.4,
  X1 = 7,
  Y1 = 2,
  Z1 = 4.2,
  Action = 0,
  MapType = 24,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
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
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(174) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2410.lbn",
    X = 7.2166,
    Y = 0.0078,
    Z = 7.4395
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 4.9507,
  Y = 0.0078,
  Z = 5.7461
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.7549,
  Y = 0.0078,
  Z = 5.7461
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 35}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
if CheckGameFlag(1651) == true and CheckGameFlag(1652) == false and CheckGameFlag(1654) == false and SearchPartyMember(1) == true and SearchPartyMember(4) == true then
  RegistFieldStartScript("/script/sub04/sub_0097g.lbn")
end
SetFieldBgmNo(8)
