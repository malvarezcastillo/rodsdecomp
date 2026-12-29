local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 8
MapInfo.Camera.Z0 = 8.2
MapInfo.Camera.X1 = 21
MapInfo.Camera.Z1 = 18
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = -2,
  Z0 = 8.3,
  X1 = 21,
  Y1 = 2,
  Z1 = 8.1,
  Action = 0,
  MapType = 8,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 15,
  Y = 0.2,
  Z = 11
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
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(115) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre0804.lbn",
    X = 13.7314,
    Y = 0.0078,
    Z = 15.2725
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 11.0032,
  Y = 0.0078,
  Z = 11.0974
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.2085,
  Y = 0.0078,
  Z = 10.8752
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.8831,
  Y = 0.0078,
  Z = 13.8745
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 13.4014,
  Y = 0.0078,
  Z = 12.4993
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.6687,
  Y = 0.0078,
  Z = 13.5032
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 36}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 6}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 3
SetFieldBgmNo(5)
