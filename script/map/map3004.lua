local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.05
MapInfo.Camera.Z0 = -4
MapInfo.Camera.X1 = 3.05
MapInfo.Camera.Z1 = 2.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.1,
  Y0 = -2,
  Z0 = -4,
  X1 = -3.3000000000000003,
  Y1 = 2,
  Z1 = 2.5,
  Action = 0,
  MapType = 30,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.1,
  Y0 = -2,
  Z0 = -4,
  X1 = 3.3000000000000003,
  Y1 = 2,
  Z1 = 2.5,
  Action = 0,
  MapType = 30,
  MapNo = 5,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(181) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3004.lbn",
    X = -2.453857,
    Y = 0.0979,
    Z = -0.998047
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -2.5115,
  Y = 0.0078,
  Z = -1.1292
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.064,
  Y = 0.0078,
  Z = -2.6494
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.1313,
  Y = 0.0078,
  Z = -1.7041
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 50}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 48}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
