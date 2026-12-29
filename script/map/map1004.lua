local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.6
MapInfo.Camera.Z0 = -6.8
MapInfo.Camera.X1 = 6.6
MapInfo.Camera.Z1 = 6.6
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.7,
  Y0 = -2,
  Z0 = -6.5,
  X1 = -6.9,
  Y1 = 2,
  Z1 = 6.5,
  Action = 0,
  MapType = 10,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.5,
  Y0 = -2,
  Z0 = -6.7,
  X1 = 6.5,
  Y1 = 2,
  Z1 = -6.9,
  Action = 0,
  MapType = 10,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.7,
  Y0 = -2,
  Z0 = -6.5,
  X1 = 6.9,
  Y1 = 2,
  Z1 = 6.5,
  Action = 0,
  MapType = 10,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.5,
  Y0 = -2,
  Z0 = 6.7,
  X1 = 6.5,
  Y1 = 2,
  Z1 = 6.9,
  Action = 0,
  MapType = 10,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.2,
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
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(194) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1004.lbn",
    X = -0.4404,
    Y = 0.0078,
    Z = 1.3774
  }
end
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(774) == true and CheckGameFlag(775) == false then
  RegistFieldStartScript("/script/sub01/sub_0037i.lbn")
end
local1 = 1
MapInfo.PopPos[local1] = {
  X = -2.9165,
  Y = 0.0078,
  Z = -3.5273
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.5952,
  Y = 0.0078,
  Z = -5.4072
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.321,
  Y = 0.0078,
  Z = -2.5874
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.4204,
  Y = 0.0078,
  Z = 0.4204
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.4204,
  Y = 0.0078,
  Z = 4.3682
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.7446,
  Y = 0.0078,
  Z = 1.7827
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 11}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 6
MapInfo.PopTime = 1
SetFieldBgmNo(5)
